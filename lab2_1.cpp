#include <iostream>
#include <fstream>
#include <string>
#include <format>
#include <vector>
#include <chrono>

void counting_sort(std::vector<std::pair<int, int>>& mass, int k) {
	std::vector<std::size_t> new_mass;
	new_mass.clear();
	new_mass.resize(k);
	for (int i = k - 1; i > 0; i--) {
		for (auto& m : mass) {
			if (m.second == i) new_mass[i]++;
		}
	}
	std::size_t counter = 0;
	for (std::size_t i = new_mass.size() - 1; i != (std::size_t)-1; i--) {
		for (auto& m : mass) {
			if ((std::size_t)m.second == i) { //m.second >= 0
				std::swap(mass[counter], m);
				counter++;
			}
		}
	}
}

class sol {
	private:
	std::size_t max_width, level = 0;
	bool cant_compute = false;
	std::vector<std::size_t> height_level, width_level;
	std::vector<std::vector<std::size_t>> units_on_level;
	public:
	sol(std::size_t n_h, std::size_t n_w, std::size_t unit, std::size_t max_wid) {
		height_level.push_back(n_h);
		width_level.push_back(n_w);
		units_on_level.push_back({unit});
		max_width = max_wid;
	}
	void pack_new_nfdh(std::size_t w, std::size_t h, std::size_t unit) {
		if (w > max_width) {
			cant_compute = true;
			return;
		}
		if (!cant_compute) {
			for (std::size_t i = level; i < width_level.size(); i++) {
				// std::cout << "mw: " << max_width << " wd: " << width_level[i] << " mw - wd: " << max_width - width_level[i] << " w: " << w << ' ' << (max_width - width_level[i] >= w) << '\n'; 
				if (max_width - width_level[i] >= w) {
					width_level[i] += w;
					units_on_level[i].push_back(unit);
					return;
				}
			}
			level++;
			height_level.push_back(h + *(height_level.end()-1));
			width_level.push_back(w);
			units_on_level.push_back({unit});
		}
	}
	void pack_new_ffdh(std::size_t w, std::size_t h, std::size_t unit) {
		if (w > max_width) {
			cant_compute = true;
			return;
		}
		if (!cant_compute) {
			for (std::size_t i = 0; i < width_level.size(); i++) {
				// std::cout << "mw: " << max_width << " wd: " << width_level[i] << " mw - wd: " << max_width - width_level[i] << " w: " << w << ' ' << (max_width - width_level[i] >= w) << '\n'; 
				if (max_width - width_level[i] >= w) {
					width_level[i] += w;
					units_on_level[i].push_back(unit);
					return;
				}
			}
			height_level.push_back(h + *(height_level.end()-1));
			width_level.push_back(w);
			units_on_level.push_back({unit});
		}
	}
	std::string ret_output_params() {
		std::string answ;
		if (cant_compute) {
			return std::format("can't compute with this width, max_width: {}\n", max_width);
		}
		for (std::size_t i = 0; i < width_level.size(); i++)
			answ.append(std::format("width level: {}, height level: {}, units on level: {}\n", width_level[i], height_level[i], units_on_level[i].size()));
		return answ;
	}
	void output_sched_ffdh(std::vector<std::pair<int, int>>& mass) {
	if (!cant_compute) {
		std::fstream fs("sched.ffdh", std::ios::out | std::ios::trunc);
		std::size_t tq = 0;
			for (auto& u : units_on_level) {
				for (auto& uu : u) {
					tq += mass[uu].first + mass[uu].second;
					fs << mass[uu].first << " " << mass[uu].second;
					if (uu != *(u.end()-1)) fs << " - ";
				}
				fs << "\n";	
			}
			tq /= max_width;
			fs << "down-top system ffdh, total time in seconds: " << *(height_level.end()-1)<< '\n';
			fs << "eps: " << (*(height_level.end()-1) - tq) / tq;
			fs.close();
		}
	}
	void output_sched_nfdh(std::vector<std::pair<int, int>>& mass) {
	if (!cant_compute) {
		std::fstream fs("sched.nfdh", std::ios::out | std::ios::trunc);
		std::size_t tq = 0;
			for (auto& u : units_on_level) {
				for (auto& uu : u) {
					tq += mass[uu].first + mass[uu].second;
					fs << mass[uu].first << " " << mass[uu].second;
					if (uu != *(u.end()-1)) fs << " - ";
				}
				fs << "\n";	
			}
			tq /= max_width;
			fs << "down-top system nfdh, total time in seconds: " << *(height_level.end()-1)<< '\n';
			fs << "eps: " << (*(height_level.end()-1) - tq) / tq;
			fs.close();
		}
	}
};

// Структура для хранения результата упаковки
struct ResultRect {
    int x, y, w, h;
};

// Дерево Победителей (Segment Tree)
class WinnerTree {
private:
    int n;
    std::vector<int> tree;

public:
    WinnerTree(int num_shelves) {
        n = 1;
        while (n < num_shelves) n *= 2;
        // Инициализируем нулями (свободного места на не созданных полках "нет")
        tree.assign(2 * n, 0);
    }

    // Обновить свободное место на полке
    void update(int idx, int remaining_w) {
        idx += n;
        tree[idx] = remaining_w;
        while (idx > 1) {
            idx /= 2;
            tree[idx] = std::max(tree[2 * idx], tree[2 * idx + 1]);
        }
    }

    // Поиск индекса первой полки, где свободное место >= required_w
    int find_first(int required_w) {
        if (tree[1] < required_w) return -1;
        int v = 1;
        while (v < n) {
            if (tree[2 * v] >= required_w) v = 2 * v;
            else v = 2 * v + 1;
        }
        return v - n;
    }
};

void run_ffdh_packing(std::vector<std::pair<int, int>> items, int bin_width) {
    int n = static_cast<int>(items.size());
	auto t = std::chrono::high_resolution_clock::now();

    WinnerTree wt(n);
    std::vector<int> shelf_y_coords;
    std::vector<int> shelf_used_w;
    std::vector<ResultRect> packed_rects;

    int total_height = 0;

    for (const auto& item : items) {
        int w = item.first;
        int h = item.second;

        // Ищем индекс первой подходящей полки
        int shelf_idx = wt.find_first(w);

        if (shelf_idx != -1) {
            // Упаковываем на существующую полку
            packed_rects.push_back({shelf_used_w[shelf_idx], shelf_y_coords[shelf_idx], w, h});
            shelf_used_w[shelf_idx] += w;
            wt.update(shelf_idx, bin_width - shelf_used_w[shelf_idx]);
        } else {
            // Создаем новую полку
            int new_shelf_idx = static_cast<int>(shelf_y_coords.size());
            
            packed_rects.push_back({0, total_height, w, h});
            
            shelf_y_coords.push_back(total_height);
            shelf_used_w.push_back(w);
            
            // Обновляем дерево: на новой полке остается bin_width - w места
            wt.update(new_shelf_idx, bin_width - w);
            
            // Высота полки в FFDH задается первым (самым высоким) элементом на ней
            total_height += h;
        }
    }

	auto d = std::chrono::duration<double, std::milli> (std::chrono::high_resolution_clock::now() - t);
	std::size_t tq = 0;
    std::ofstream outfile("sched.ffdh");
    if (outfile.is_open()) {
        for (const auto& r : packed_rects) {
			tq += r.x + r.y;
            outfile << r.x << " " << r.y << " " << r.w << " " << r.h << "\n";
        }
		outfile << "total time in seconds: " << total_height << '\n';
		outfile << "eps: " << (total_height - tq) / tq;
        outfile.close();
        std::cout << d << '\n';
    } else {
        std::cerr << "Error: Could not open file for writing.\n";
    }
}

int main(int argc, char** argv) {
	std::string alg;
	std::vector<std::pair<int, int>> boxes;
	std::size_t width;
	bool alg_choice = false; // 0 - NFDH 1 - FFDH 
	if (argc == 4) {
		std::fstream fs(argv[1], std::ios::in);
		if (!fs.is_open()) {
			std::cerr << "error while opening file\n";
			fs.close();
			return -2;
		}
		if (std::atoi(argv[2]) <= 0) {
			fs.close();
			std::cerr << "sum of n cant be negative";
			return -3;
		}
		width = std::atoi(argv[2]);
		alg.clear();
		alg.append(argv[3]);
		if (alg.find("FFDH") == (std::size_t) -1 && alg.find("NFDH") == (std::size_t) -1)
		{
			std::cerr << "algorythm may only be NFDH pr FFDH\n";
			fs.close();
			return -4;
		}	
		if (alg.find("FFDH") != (std::size_t) -1)
			alg_choice = true;
		if (alg.find("NFDH") != (std::size_t) -1)
			alg_choice = false;
		while(!fs.eof()) {
			// x - ширина, y - высота
			int x, y;
			fs >> x >> y;
			boxes.push_back({x, y});
		}
		fs.close();
		int max_hieght = 0;
		for (auto& b : boxes) {
			if (b.second > max_hieght) max_hieght = b.second;
		}
		counting_sort(boxes, max_hieght+1);
		auto t = std::chrono::high_resolution_clock::now();
		if (alg_choice) { //FFDH
			int max_bin_width = 0;
			for (const auto& p : boxes) {
				if (p.first > max_bin_width) {
					max_bin_width = p.first;
				}
			}
			run_ffdh_packing(boxes, max_bin_width);
		}
		else { // NFDH
			sol test(max_hieght, boxes[0].first, 0, width);
			for (std::size_t i = 1; i < boxes.size(); i++) {
				test.pack_new_nfdh(boxes[i].first, boxes[i].second, i);
			}
			auto d = std::chrono::duration<double, std::milli> (std::chrono::high_resolution_clock::now() - t);
			std::cout << d << '\n';
			test.output_sched_nfdh(boxes);
		}
	}
	else {
		std::cerr << "programm strat is:\n" << argv[0] << " <filename> n \"NFDH\"|\"FFDH\"\n";
		return -1;
	}
	return 0;
}
