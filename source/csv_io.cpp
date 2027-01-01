#include "scheduler.h"
#include <stdexcept>

// Di
void validate(const std::vector<Process>&) { throw std::logic_error("TODO: validate"); }
std::vector<Process> readCsv(const std::string&) { throw std::logic_error("TODO: readCsv"); }
void writeCsv(const std::string&, const Result&) { throw std::logic_error("TODO: writeCsv"); }
