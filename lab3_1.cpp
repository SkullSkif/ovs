#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <limits>
#include <chrono>

std::vector<std::vector<double>> prices_matrix;
std::random_device r_d;
std::mt19937 mt(r_d());

class center {
    private:
    std::vector<double> optimal_strat, fuse_strat;
    std::vector<int> counters;
    std::size_t size;
    public:
    center(int n) { optimal_strat.resize(n); fuse_strat.resize(n); counters.resize(n); size = n; }
    void add_choise(int index) {
        counters[index]++;
        for (std::size_t q = 0; q < size; q++) {
            optimal_strat[q] += prices_matrix[q][index];
        }
    }
    std::size_t get_min_id() {
        std::size_t id = 0;
        double ret = std::numeric_limits<double>::max();
        for (std::size_t q = 0; q < size; q++) {
            if (optimal_strat[q] < ret) { 
                ret = optimal_strat[q];
                id = q;
            }
        }
        return id;
    }
    double get_min() {
        double ret = std::numeric_limits<double>::max();
        for (auto& q : optimal_strat) {
            if (q < ret)
                ret = q;
        }
        return ret;
    }
    void make_strateges(int iterations) {
        for (std::size_t q = 0; q < size; q++) {
            fuse_strat[q] = counters[q] / (double)iterations;
        }
    }
    void output_matrix() {
        for (auto& m : fuse_strat) {
            std::cout << m << " ";
        }
        std::cout << '\n';
    }
};

class disp {
    private:
    std::vector<double> optimal_strat, fuse_strat;
    std::vector<int> counters;
    std::size_t size;
    public:
    disp(int n) { optimal_strat.resize(n); fuse_strat.resize(n); counters.resize(n); size = n; }
    void add_choise(int index) {
        counters[index]++;
        for (std::size_t q = 0; q < size; q++) {
            optimal_strat[q] += prices_matrix[index][q];
        }
    }
    std::size_t get_max_id() {
        std::size_t id = 0;
        double ret = std::numeric_limits<double>::min();
        for (std::size_t q = 0; q < size; q++) {
            if (optimal_strat[q] > ret) { 
                ret = optimal_strat[q];
                id = q;
            }
        }
        return id;
    }
    double get_max() {
        double ret = std::numeric_limits<double>::min();
        for (auto& q : optimal_strat) {
            if (q > ret)
                ret = q;
        }
        return ret;
    }
    void make_strateges(int iterations) {
        for (std::size_t q = 0; q < size; q++) {
            fuse_strat[q] = counters[q] / (double)iterations;
        }
    }
    void output_matrix() {
        for (auto& m : fuse_strat) {
            std::cout << m << " ";
        }
        std::cout << '\n';
    }
};

void calculate_matrix(double c1, double c2, double c3) {
    for (std::size_t i = 0; i < prices_matrix.size(); i++) {
        for (std::size_t j = 0; j < prices_matrix.size(); j++) {
            if (j <= i) {
                prices_matrix[i][j] = j * c1 + (i - j) * c2;
            }
            else {
                prices_matrix[i][j] = i * c2 + (j - i) * c3;
            }
        }
    }
}

int main(int argc, char** argv) {
    if (argc != 6 && argc != 2) {
        std::cerr << "programm launching:\n" << argv[0] << " <n> <c1> <c2> <c3> <epsilon>\n" << argv[0] << " <file>\n";
        return -1;
    }
    double c1, c2, c3, eps;
    int n, its = 2000000;
    if (argc == 6)
        n = std::atoi(argv[1]), c1 = std::atof(argv[2]), c2 = std::atof(argv[3]), c3 = std::atof(argv[4]), eps = std::atof(argv[5]);
    else if (argc == 2) {
        std::fstream in(argv[1], std::ios::in);
        if (!in.is_open()) {
            std::cerr << "cant open file\n";
            return -3;
        }
        in >> n >> c1 >> c2 >> c3 >> eps;
        in.close();
    }
    if (c1 > (c2 > c3 ? c3 : c2) ) {
        std::cerr << "c1 must be lower than min {c2, c3}\n";
        return -2;
    }
    n += 1;
    prices_matrix.resize(n);
    for (auto& p_m : prices_matrix) 
        p_m.resize(n);
    calculate_matrix(c1, c2, c3);
    std::cout << "matrix:\n";
    for (auto& m : prices_matrix) {
        for (auto& q : m) {
            std::cout << q << ' ';
        }
        std::cout << '\n';
    }
    disp new_disp(n);
    center new_center(n);
    std::uniform_int_distribution<int> dis(0, n-1);
    auto t = std::chrono::high_resolution_clock::now();
    for (int q = 0; q < its; q++) {
        if (q == 0) {
            // int i = dis(mt), j = dis(mt);
            new_disp.add_choise(0);
            new_center.add_choise(0);
        }
        else {
            int i = new_disp.get_max_id(), j = new_center.get_min_id();
            new_disp.add_choise(j);
            new_center.add_choise(i);
        }
    }
    new_center.make_strateges(its);
    new_disp.make_strateges(its);
    auto d = std::chrono::duration<double, std::milli> (std::chrono::high_resolution_clock::now() - t);
    std::cout << "iterations count: " << its << '\n'; 
    std::cout << "value of game is: " << (1.0 / (2.0 * its) * (new_disp.get_max() + new_center.get_min())) << '\n';
    std::cout << "center strateges: \n";
    new_center.output_matrix();
    std::cout << "disp strateges: \n" ;
    new_disp.output_matrix();
    std::cout << "time to evaluate: " << d << '\n';
    return 0;
}