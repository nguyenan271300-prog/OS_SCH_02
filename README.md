# OS_SCH_02: SJF không độc quyền và SRTF

## Yêu cầu
Windows, g++ (MinGW-w64) hỗ trợ C++17, đã thêm vào PATH.

## Build và chạy
Trong terminal VS Code, tại thư mục gốc:

    .\build.bat

Lệnh này build và chạy test, sau đó build và mở ứng dụng. Bấm **Mo CSV va chay**, chọn `input/sample.csv`.

## Input
CSV có header `pid,arrival,burst`; arrival 0..1e9, burst 1..1e9, PID không trùng, không chứa dấu phẩy.

## Output (dự kiến)
Bấm **Xuat CSV**, chọn thư mục `output` và nhập tên (vd `kq`): được `kq_sjf_trace.csv`, `kq_sjf_metrics.csv` và 2 file `kq_srtf_...`.

## Quy tắc
- Tie: burst (SRTF: thời gian còn lại), rồi arrival, rồi PID theo thứ tự chuỗi.
- SRTF chỉ cắt ngang khi tiến trình khác còn lại nhỏ hơn hẳn.
- Chuyển CPU: đổi sang tiến trình khác, không tính lần nạp đầu, bỏ qua IDLE; chi phí chuyển coi như 0.
