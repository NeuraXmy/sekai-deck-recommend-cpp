#include <chrono>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <numeric>

inline std::unordered_map<std::string, std::vector<long long>> timer_statistics = {};

class Timer {
private:
    std::chrono::high_resolution_clock::time_point start_time;
    std::string name;

public:

    Timer(const std::string& timer_name = "") : name(timer_name) {
        start_time = std::chrono::high_resolution_clock::now();
    }

    long long elapsed() {
        auto end_time = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time).count();
        return static_cast<long long>(duration);
    }

    void print(bool slient = false, bool reset = true) {
        auto end_time = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end_time - start_time).count();
        if (!slient) {
            std::cout << name << " took " << duration << " ns." << "\n";
        }
        timer_statistics[name].push_back(duration);
        if (reset) {
            start_time = std::chrono::high_resolution_clock::now();
        }
    }

    static void printStatistics() {
        for (const auto& [name, durations] : timer_statistics) {
            std::cout << name << " took " 
            << std::accumulate(durations.begin(), durations.end(), 0LL) / durations.size() << " ns. (" 
            << std::to_string(durations.size()) << " calls)" << "\n";
        }
    }
};