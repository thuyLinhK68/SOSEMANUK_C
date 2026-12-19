# SOSEMANUK bằng C (C11) – bài tập lớn Lý thuyết mật mã

Chuyển trực tiếp các thuật toán của repo Python
https://github.com/trinhvandai05/sosemanuk_ltmm (commit b20dd94)
sang C11. Không phụ thuộc Python hay thư viện mật mã ngoài.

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

## Chạy trên Windows 11
1. Giải nén gói vào một thư mục (có thể để cạnh repo Python).
2. Cài GCC hỗ trợ C11 (ví dụ MinGW-w64), thêm thư mục bin vào PATH.
3. Mở CMD tại thư mục SOSEMANUK_C. Gõ gcc --version để kiểm tra.
4. Bấm đúp build_and_test.bat hoặc từ CMD chạy:
   build_and_test.bat
5. Sau khi build, chạy riêng:
   sosemanuk_tests.exe
   sosemanuk_demo.exe
6. Chạy một nhóm, ví dụ:
   sosemanuk_tests.exe fsm
   sosemanuk_tests.exe system
   sosemanuk_tests.exe math
   Các nhóm: math, key_setup, iv_setup, lfsr, fsm, gen_key_stream, system.

Nếu dùng VS Code: mở cả thư mục và chạy build_and_test.bat bằng terminal CMD.
Không biên dịch src/main.c cùng tests/test_main.c vì cả hai có hàm main.

Trên Linux:
    make
    make test
    ./sosemanuk_demo

## API C
Khai báo sosemanuk_ctx ctx, rồi gọi sosemanuk_init(&ctx,key,key_len,iv,16).
Key là mảng byte (1–32 byte), IV là mảng byte (16 byte).
sosemanuk_generate(&ctx,output,n) sinh n byte; gọi nhiều lần vẫn nối tiếp đúng.
sosemanuk_xor(&ctx,input,output,n) thực hiện XOR với luồng khóa.
Khởi tạo lại cùng key/IV để giải mã một bản mã đã tạo.
Không tái sử dụng cùng key/IV cho hai thông điệp khác nhau.
Mã trả về 0 là thành công, -1 là đầu vào không hợp lệ (ở API trả về int).
Các API cấp thấp nhận mảng kích thước cố định; C không biết độ dài mảng
thật từ con trỏ, nên caller bắt buộc cấp đủ số phần tử theo header.
Dùng uint32_t để cộng/nhân tràn theo mod 2^32; xử lý byte little-endian
tường minh, tránh phụ thuộc kiến trúc máy tính.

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

Cấu trúc 56 ca không phải bản sao 1:1 của unittest Python: bỏ các test độ
dài mảng cấp thấp do C dùng mảng kích thước cố định; bù bằng test endian,
context độc lập, đọc nhiều đoạn, XOR tại chỗ và đan xen generate/XOR.
Mỗi ca dùng CHECK/EQ/SAME, không dùng assert có thể bị tắt bởi NDEBUG.
Kiểm tra thêm 128 tổ hợp S-box và 128 mẫu nghịch đảo alpha.

## Benchmark
A. Tính tay (ví dụ):
- ROTL8(0x12345678) = 0x34567812.
- LFSR [1,2,3,0x100,5,6,7,8,9,10] => 0x10B.
- FSM R1=1, R2=2, s[1]=3, s[8]=4, s[9]=5:
  R1'=9, R2'=0x32A983AA, f=0x32A983A4.
- Gen keystream f=[0,0,0,0], s=[1,2,3,4] => [1,2,3,0xFFFFFFFB].
- Các hằng số khóa/IV/luồng nội bộ của repo được kiểm tra regression,
  không tự nhận là vector chuẩn quốc tế độc lập.

B. Vector bên ngoài:
https://github.com/weidai11/cryptopp/blob/master/TestVectors/sosemanuk.txt
- Key A7C083FEB7, IV 00112233445566778899AABBCCDDEEFF.
  Khớp 160 byte; 16 byte đầu: FE81D2162C9A100D04895C454A77515B.
- eSTREAM Set 6 vector 3: XOR digest 64 byte từ luồng 131072 byte.
Tài liệu: https://cr.yp.to/streamciphers/sosemanuk/desc.pdf

## Giới hạn
Đây là bản mô phỏng giáo dục, không phải thư viện mật mã production.
Chưa có xác thực toàn vẹn, bảo vệ side-channel, quản lý key/IV, hoặc
xóa khóa an toàn trong RAM. Không dùng trực tiếp bảo vệ dữ liệu thực tế.
Script Windows được cung cấp nhưng chưa chạy trực tiếp trên Windows.
Không push lên GitHub; đây là dự án C tách riêng.
