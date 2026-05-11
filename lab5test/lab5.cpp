#include <iostream>

long double ph(int N, int p, int l, int m) {
    if (l >= N - m) {
        return (N - l) * p;
    }
    else if (l < (N-m) && l >= 0){
        return m * p;
    }
    return 0;
}

int main(int argc, char** argv) {
    if (argc != 6) {
        std::cerr << "program launch:\n" << argv[0] << " <N>, <a>, <m>, <n>, <phi>\n";
        return -1;
    }
    int phi = std::atoi(argv[5]), m = std::atoi(argv[3]), n = std::atoi(argv[4]), N = std::atoi(argv[1]);
    long double alpha = std::atof(argv[2]);
    long double exp_val = 0;
    for (int q = n+1; q <= N; q++) {
        long double first = 1;
        for (int v = n; v < q; v++) {
            first *= (ph(N, phi, v, m) / (v * alpha));
        }
        exp_val += (1 / (q * alpha) * first);
    }
    exp_val +=  1 / (n * alpha);
    long double time = 0;
    if (n == 1) {
        time = 1 / ph(N, phi, 0, m);
    }
    else {
        long double f = 1, s = 0, lst = 1;
        for (int fs = 1; fs <= n - 1; fs++) {
            for (int ff = fs; ff < n - 1; ff++) {
                f *= (ff * alpha) / ph(N, phi, f, m);
            }
            s += (1 / (fs * alpha)) * f;
            f = 1;
        }
        for (int tf = 1; tf < n-1; tf++) {
            lst *= (tf * alpha) / ph(N, phi, tf, m);;
        }
        time = (1 / ph(N, phi, 0, m)) * lst + s;
    }
    std::cout << exp_val << ';' << time << '\n';
}