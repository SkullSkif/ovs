#include <fstream>
#include <random>
#include <format>

std::random_device r_d;
std::mt19937 mt(r_d());
std::uniform_int_distribution<> r_j(1, 1024);
std::uniform_int_distribution<> t_j(1, 100);

int main() {
    for (int i = 1; i <= 10; i++) {
        std::fstream fs (std::format("gen{}.out", 500 * i), std::ios::out | std::ios::trunc);
        for (int j = 0; j < i * 500; j++) {
            fs << r_j(mt) << " " << t_j(mt) << "\n";
        }
        fs.close();
    }
}