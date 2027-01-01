#pragma once
#include <string>
#include <vector>

// Kieu du lieu
struct Process { std::string pid; long long arrival = 0; long long burst = 1; };
struct Segment { std::string pid; long long start = 0; long long end = 0; };  // [start,end), "IDLE" = CPU ranh
struct Metrics { std::string pid; long long completion = 0, turnaround = 0, waiting = 0, response = 0; };
struct Result {
    std::vector<Segment> timeline;
    std::vector<Metrics> metrics;
    int contextSwitches = 0;
    int preemptions = 0;
};

// Thuat toan (Di, Vy)
void validate(const std::vector<Process>& input);   // nem std::invalid_argument
Result runSJF(const std::vector<Process>& input);
Result runSRTF(const std::vector<Process>& input);

// Chi so (Thuy Tien)
void computeMetrics(const std::vector<Process>& input, Result& result);
double averageWaiting(const Result& r);
double averageTurnaround(const Result& r);
double averageResponse(const Result& r);

// CSV (Di)
std::vector<Process> readCsv(const std::string& path);   // nem std::runtime_error
// Tao <prefix>_trace.csv va <prefix>_metrics.csv
void writeCsv(const std::string& prefix, const Result& result);
