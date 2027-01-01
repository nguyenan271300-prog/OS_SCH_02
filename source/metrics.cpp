#include "scheduler.h"
#include <stdexcept>

// Thuy Tien
void computeMetrics(const std::vector<Process>&, Result&) {
    throw std::logic_error("TODO: computeMetrics");
}
double averageWaiting(const Result&) { throw std::logic_error("TODO"); }
double averageTurnaround(const Result&) { throw std::logic_error("TODO"); }
double averageResponse(const Result&) { throw std::logic_error("TODO"); }
