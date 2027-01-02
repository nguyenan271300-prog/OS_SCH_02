#include "scheduler.h"
#include <stdexcept>
#include <algorithm>
#include <limits>
#include <vector>

// Vy
Result runSRTF(const std::vector<Process>& input) {
    // Kiểm tra dữ liệu đầu vào (hàm của Di)
    validate(input);

    Result result;
    const size_t n = input.size();
    if (n == 0) {
        return result;
    }

    // Lưu thời gian còn lại (remaining time) cho từng tiến trình
    std::vector<long long> remaining(n);
    for (size_t i = 0; i < n; ++i) {
        remaining[i] = input[i].burst;
    }

    size_t completed = 0;
    long long currentTime = 0;
    int currentIdx = -1;            // -1 nếu chưa chạy gì hoặc đang IDLE
    std::string currentPid = "";    // "" ở bước khởi đầu
    long long segmentStart = 0;

    while (completed < n) {
        int bestIdx = -1;
        long long minRemaining = std::numeric_limits<long long>::max();

        // Tìm tiến trình đã đến (arrival <= currentTime) và chưa xong (remaining > 0)
        for (size_t i = 0; i < n; ++i) {
            if (input[i].arrival <= currentTime && remaining[i] > 0) {
                bool isBetter = false;

                if (remaining[i] < minRemaining) {
                    isBetter = true;
                } else if (remaining[i] == minRemaining && bestIdx != -1) {
                    // Quy tắc phá hòa (Tie-breaking): Remaining -> Arrival -> PID
                    if (input[i].arrival < input[bestIdx].arrival) {
                        isBetter = true;
                    } else if (input[i].arrival == input[bestIdx].arrival &&
                               input[i].pid < input[bestIdx].pid) {
                        isBetter = true;
                    }
                }

                if (isBetter) {
                    minRemaining = remaining[i];
                    bestIdx = static_cast<int>(i);
                }
            }
        }

        // Nếu không có tiến trình nào sẵn sàng -> CPU rảnh ("IDLE")
        if (bestIdx == -1) {
            if (currentPid != "IDLE") {
                if (!currentPid.empty()) {
                    result.timeline.push_back({currentPid, segmentStart, currentTime});
                }
                currentPid = "IDLE";
                currentIdx = -1;
                segmentStart = currentTime;
            }

            // Nhảy thẳng đến thời điểm tiến trình tiếp theo xuất hiện (tránh lặp vô ích khi số lớn)
            long long nextArrival = std::numeric_limits<long long>::max();
            for (size_t i = 0; i < n; ++i) {
                if (remaining[i] > 0 && input[i].arrival > currentTime) {
                    nextArrival = std::min(nextArrival, input[i].arrival);
                }
            }
            currentTime = nextArrival;
            continue;
        }

        const std::string& nextPid = input[bestIdx].pid;

        // Xử lý khi có sự thay đổi tiến trình trên CPU
        if (nextPid != currentPid) {
            if (!currentPid.empty()) {
                result.timeline.push_back({currentPid, segmentStart, currentTime});

                // Đếm chuyển CPU: đổi sang tiến trình khác, không tính lần nạp đầu, bỏ qua IDLE
                if (currentPid != "IDLE") {
                    result.contextSwitches++;
                    // Nếu tiến trình cũ chưa chạy xong (remaining > 0) -> Preemption
                    if (currentIdx != -1 && remaining[currentIdx] > 0) {
                        result.preemptions++;
                    }
                }
            }
            currentPid = nextPid;
            currentIdx = bestIdx;
            segmentStart = currentTime;
        }

        // Tính bước nhảy thời gian (nhảy tới sự kiện tiếp theo: tiến trình xong hoặc có tiến trình mới đến)
        long long step = remaining[bestIdx];
        for (size_t i = 0; i < n; ++i) {
            if (remaining[i] > 0 && input[i].arrival > currentTime) {
                step = std::min(step, input[i].arrival - currentTime);
            }
        }

        currentTime += step;
        remaining[bestIdx] -= step;
        if (remaining[bestIdx] == 0) {
            completed++;
        }
    }

    // Lưu đoạn chạy cuối cùng vào timeline
    if (!currentPid.empty()) {
        result.timeline.push_back({currentPid, segmentStart, currentTime});
    }

    // Gọi hàm tính chỉ số (hàm của Thuỷ Tiên)
    computeMetrics(input, result);

    return result;
}