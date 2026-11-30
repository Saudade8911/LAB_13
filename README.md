# Lập lịch kiểm tra thiết bị – Bài thực hành 2: Thuật toán tham lam

## 1. Giới thiệu

Chương trình cài đặt giải pháp lập lịch kiểm tra thiết bị bằng ngôn ngữ C++.

Chương trình sử dụng **thuật toán tham lam (Greedy Algorithm)** để lựa chọn số lượng công việc kiểm tra tối đa trong một ca làm việc, với điều kiện không có hai công việc được chọn bị chồng lấn thời gian.

Chương trình hỗ trợ khởi tạo dữ liệu công việc, kiểm tra tính hợp lệ, sắp xếp theo thời gian kết thúc, lựa chọn công việc tối ưu và hiển thị kết quả. Ngoài ra, chương trình tự động thực hiện 5 trường hợp kiểm thử theo yêu cầu của đề bài.

## 2. Cấu trúc dữ liệu

### 2.1. Cấu trúc Activity

```cpp
struct Activity {
    char id;
    string name;
    int start;
    int finish;
};
```

Trong đó:

- `id`: Mã định danh của công việc.
- `name`: Tên thiết bị hoặc công việc cần kiểm tra.
- `start`: Thời điểm bắt đầu, tính bằng số phút kể từ 00:00.
- `finish`: Thời điểm kết thúc, tính bằng số phút kể từ 00:00.

Ví dụ:

- 08:00 được chuyển thành 480 phút.
- 09:00 được chuyển thành 540 phút.
- 12:00 được chuyển thành 720 phút.

### 2.2. Cách tổ chức dữ liệu

Dữ liệu được quản lý thông qua cấu trúc `Activity` và mảng một chiều, giúp lưu trữ thông tin các công việc cần kiểm tra.

Mỗi phần tử trong mảng chứa mã công việc, tên công việc, thời gian bắt đầu và thời gian kết thúc.

Số lượng phần tử được xác định bằng biểu thức:

```cpp
int n = sizeof(a) / sizeof(a[0]);
```

Chương trình sử dụng mảng thông thường, không sử dụng `vector`, `map`, `set` hoặc các thuật toán sắp xếp có sẵn như `sort()` và `qsort()`.

## 3. Các chức năng

Chương trình cung cấp các chức năng chính sau:

- **F1 - Khởi tạo dữ liệu:** Tạo danh sách các công việc kiểm tra thiết bị theo dữ liệu mẫu trong đề bài.
- **F2 - Kiểm tra dữ liệu:** Kiểm tra số lượng công việc và tính hợp lệ của thời gian bắt đầu, kết thúc.
- **F3 - Sắp xếp công việc:** Sắp xếp danh sách theo thời gian kết thúc tăng dần bằng thuật toán Bubble Sort. Nếu hai công việc có cùng thời gian kết thúc, ưu tiên công việc có thời gian bắt đầu sớm hơn.
- **F4 - Lựa chọn công việc:** Áp dụng thuật toán tham lam để lựa chọn các công việc không bị chồng lấn thời gian.
- **F5 - Hiển thị kết quả:** In danh sách công việc sau khi sắp xếp, danh sách được chọn, danh sách bị bỏ qua và tổng số công việc được chọn.
- **F6 - Kiểm thử:** Tự động thực hiện 5 trường hợp kiểm thử theo yêu cầu của đề bài.

## 4. Các hàm chính

| Hàm | Chức năng |
|---|---|
| `printTime()` | Hiển thị thời gian từ số phút theo định dạng HH:MM. |
| `printActivity()` | In thông tin mã, tên và thời gian của một công việc. |
| `checkData()` | Kiểm tra số lượng công việc và tính hợp lệ của dữ liệu thời gian. |
| `sortActivities()` | Sắp xếp danh sách công việc bằng thuật toán Bubble Sort. |
| `runTestCase()` | Thực hiện kiểm tra dữ liệu, sắp xếp, lựa chọn công việc và hiển thị kết quả của từng test case. |
| `main()` | Khởi tạo dữ liệu và lần lượt thực hiện 5 trường hợp kiểm thử. |

### 4.1. Nguyên tắc hoạt động của thuật toán tham lam

Thuật toán được thực hiện theo các bước:

1. Sắp xếp danh sách công việc theo thời gian kết thúc tăng dần.
2. Nếu hai công việc có cùng thời gian kết thúc, ưu tiên công việc có thời gian bắt đầu sớm hơn.
3. Khởi tạo `last_finish = -1` và `count = 0`.
4. Duyệt lần lượt danh sách đã sắp xếp.
5. Nếu thời gian bắt đầu của công việc hiện tại lớn hơn hoặc bằng thời gian kết thúc của công việc được chọn trước đó (`start >= last_finish`), tiến hành chọn công việc.
6. Cập nhật `last_finish = finish` và tăng `count` lên 1.
7. In danh sách công việc được chọn, công việc bị bỏ qua và tổng số lượt kiểm tra.

Quy ước: Công việc mới được phép bắt đầu đúng thời điểm công việc trước kết thúc.

## 5. Cách chạy chương trình

### 5.1. Biên dịch

Sử dụng trình biên dịch hỗ trợ C++11 trở lên.

```bash
g++ -std=c++11 main.cpp -o schedule
```

### 5.2. Chạy chương trình

Trên Windows:

```bash
schedule.exe
```

Trên Linux hoặc macOS:

```bash
./schedule
```

Chương trình sẽ tự động chạy lần lượt 5 test case và hiển thị kết quả trên màn hình console. Người dùng không cần nhập dữ liệu từ bàn phím.

## 6. Kiểm thử

Chương trình được kiểm thử với 5 trường hợp theo yêu cầu của đề bài.

| STT | Chức năng kiểm thử | Kết quả mong đợi |
|---|---|---|
| 1 | TC01 - 8 công việc theo dữ liệu mẫu | Chọn A, C, E, F, H; tổng 5 công việc. |
| 2 | TC02 - Hai công việc liền kề (08:00–09:00), (09:00–10:00) | Chọn cả 2 công việc vì công việc sau bắt đầu đúng lúc công việc trước kết thúc. |
| 3 | TC03 - Hai công việc (08:00–10:00), (09:00–10:00) | Chọn 1 công việc. |
| 4 | TC04 - Danh sách rỗng (n = 0) | Không chọn công việc nào; tổng số công việc bằng 0. |
| 5 | TC05 - Thời gian kết thúc nhỏ hơn hoặc bằng thời gian bắt đầu (finish <= start) | Từ chối dữ liệu không hợp lệ. |

### 6.1. Kết quả kiểm thử thực tế

- **TC01:** Chọn A, C, E, F, H; tổng cộng 5 công việc.
- **TC02:** Chọn cả hai công việc A và B; tổng cộng 2 công việc.
- **TC03:** Chọn công việc A; tổng cộng 1 công việc.
- **TC04:** Danh sách rỗng; không có công việc nào được chọn.
- **TC05:** Chương trình phát hiện thời gian không hợp lệ và từ chối dữ liệu.

Kết quả: Cả 5 trường hợp kiểm thử đều đạt yêu cầu.

## 7. Ví dụ cấu trúc dữ liệu

Dữ liệu mẫu gồm 8 công việc kiểm tra thiết bị theo đề bài:

| Mã việc | Thiết bị / công việc | Bắt đầu | Kết thúc |
|---|---|---|---|
| A | Kiểm tra máy nén | 08:00 | 09:00 |
| B | Kiểm tra máy phát | 08:30 | 10:00 |
| C | Kiểm tra bơm nước | 09:00 | 09:45 |
| D | Kiểm tra điều hòa | 09:30 | 11:00 |
| E | Kiểm tra quạt hút | 09:45 | 10:30 |
| F | Kiểm tra cảm biến | 10:30 | 11:15 |
| G | Kiểm tra tủ điện | 11:00 | 12:00 |
| H | Kiểm tra van áp lực | 11:15 | 12:00 |

Kết quả lựa chọn sau khi áp dụng thuật toán tham lam:

**A → C → E → F → H**

Tổng số lượt kiểm tra được chọn: **5**.

Các công việc bị bỏ qua: **B, D, G**.

## 8. Đặc điểm của chương trình

- Sử dụng cấu trúc `struct` để tổ chức dữ liệu công việc rõ ràng.
- Sử dụng mảng một chiều, phù hợp với phạm vi kiến thức C++ cơ bản.
- Chuyển đổi thời gian thành số phút để thuận tiện cho việc so sánh.
- Tự xây dựng thuật toán Bubble Sort, không sử dụng hàm sắp xếp có sẵn.
- Áp dụng thuật toán tham lam để tối đa hóa số lượng công việc không chồng lấn.
- Xử lý trường hợp hai công việc liền kề về thời gian.
- Có chức năng kiểm tra dữ liệu không hợp lệ và xử lý danh sách rỗng.
- Tự động thực hiện 5 test case và hiển thị kết quả tương ứng.
- Độ phức tạp thời gian của chương trình là O(n²), do sử dụng thuật toán Bubble Sort.

## 9. Thông tin sinh viên

- Họ và tên: Phạm Tùng Lâm
- Mã sinh viên: A52505
- Lớp: TC3801
- **Học phần:** Cấu trúc dữ liệu và giải thuật
- **Bài thực hành:** Bài thực hành 2 - Thuật toán tham lam
- **Tên bài toán:** Lập lịch kiểm tra thiết bị
