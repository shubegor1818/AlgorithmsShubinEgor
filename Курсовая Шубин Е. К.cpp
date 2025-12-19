#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <algorithm>
#include <iomanip>
using namespace std;

template <typename Type>
long long linear_search(const vector<Type>& vec, const Type& x) {
    long long n = vec.size();
    for (long long i = 0; i < n; i++) {
        if (vec[i] == x) {
            return i;
        }
    }
    return -1;
}

template <typename Type>
long long interpolation_search(const vector<Type>& vec, const Type& x) {
    long long low = 0;
    long long high = vec.size() - 1;
    if (high < 0 || x < vec[low] || x > vec[high]) {
        return -1;
    }
    while (low <= high && x >= vec[low] && x <= vec[high]) {
        if (vec[high] == vec[low]) {
            if (vec[low] == x) return low;
            else return -1;
        }
        long long pos = low + ((x - vec[low]) * (high - low)) / (vec[high] - vec[low]);
        if (pos < low) pos = low;
        if (pos > high) pos = high;
        if (vec[pos] == x) { return pos; }
        else if (vec[pos] < x) { low = pos + 1; }
        else { high = pos - 1; }
    }
    return -1;
}

vector<long long> generate(long long size, long long min, long long max) {
    vector<long long> vec(size);
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<long long> dist(min, max);
    for (size_t i = 0; i < size; ++i) {
        vec[i] = dist(gen);
    }
    sort(vec.begin(), vec.end());
    return vec;
}

int main() {
    vector<long long> nn = { 10, 20, 50, 100, 200, 500, 1000, 2000, 5000, 10000 };
    cout << fixed << setprecision(6);  
    for (auto n : nn) {
        int k = 10000;
        double t1 = 0.0, t2 = 0.0, t3 = 0.0;
        vector<long long> vec = generate(n, 0, 100000000);
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<size_t> index_dist(0, n - 1);
        for (int i = 0; i < k; ++i) {
            size_t index = index_dist(gen);
            long long x = vec[index];

            auto start1 = chrono::high_resolution_clock::now();
            linear_search(vec, x);
            auto end1 = chrono::high_resolution_clock::now();
            t1 += chrono::duration<double, chrono::milliseconds::period>(end1 - start1).count();

            auto start2 = chrono::high_resolution_clock::now();
            interpolation_search(vec, x);
            auto end2 = chrono::high_resolution_clock::now();
            t2 += chrono::duration<double, chrono::milliseconds::period>(end2 - start2).count();

            auto start3 = chrono::high_resolution_clock::now();
            find(vec.begin(), vec.end(), x);
            auto end3 = chrono::high_resolution_clock::now();
            t3 += chrono::duration<double, chrono::milliseconds::period>(end3 - start3).count();
        }
        t1 /= k;
        t2 /= k;
        t3 /= k;
        cout << n << ' ' << t1 << ' ' << t2 << ' ' << t3 << endl << flush;
    }
    return 0;
}
