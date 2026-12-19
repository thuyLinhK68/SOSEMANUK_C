# SOSEMANUK bằng C (C11) – bài tập lớn Lý thuyết mật mã

## Cấu trúc
- include/sosemanuk.h: prototype, context và kiểu dữ liệu.
- src/smath.c: ROTL32, S-box, LT, GF(2^8), nhân/chia alpha, little-endian.
- src/key_setup.c: đệm key, 8 từ, mở rộng 108 từ, sinh 25 khóa con.
- src/iv_setup.c: Serpent24 và khởi tạo 10 LFSR + 2 FSM.
- src/LFSR.c: cập nhật và dịch thanh ghi.
- src/FSM.c: MUX, TRANS, cập nhật R1/R2.
- src/gen_key_stream.c: S-box S2 và XOR sinh 4 từ.
- src/sosemanuk.c: tích hợp đầy đủ thuật toán, bộ đệm 16 byte và XOR.
- src/main.c: demo sinh luồng khóa và mã hóa/giải mã.
- tests/: 7 nhóm kiểm thử; test_main.c điều phối, test.h là macro kiểm tra,
  vectors.h chứa dữ liệu tham chiếu.
- build_and_test.bat: biên dịch và chạy trên Windows.
- Makefile: biên dịch trên Linux/macOS có GCC/make.
- test_results.txt: log chạy test thật; demo_results.txt: log demo;
  verification.txt: kết quả đối chiếu Python và sanitizer.

## Bộ test (56 ca)
| Module | Ca test |
|---|---:|
| Math | 15 |
| Key Setup | 7 |
| IV Setup | 6 |
| LFSR | 4 |
| FSM | 6 |
| Gen keystream | 5 |
| Toàn hệ thống | 13 |
| Tổng | 56 |