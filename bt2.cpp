#include <iostream>
#include <string>
using namespace std;

int convertDecimal(int A[], int n = 8) {
    int res = 0;
    for (int i = 1; i < n; i++) {
        res = (res << 1) | A[i];
    }
    // Nếu bit dấu (A[0]) là 1, thì giá trị thực = res - 2^(n-1)
    if (A[0] == 1) {
        res -= (1 << (n - 1));
    }
    return res;
}

void transfer(int a[], string bits) {
    for (int i = 0; i < bits.size(); i++)
        a[i] = int(bits[i]) - 48;
}

string sum(int a[], int b[]) {
    int nho = 0;
    string res = "";

    for (int i = 7; i >= 0; i--) {
        int kq = a[i] + b[i] + nho;

        if (kq >= 2) {
            nho = 1;
            kq = kq % 2; 
        }
        else
            nho = 0;
        
        res = char(kq + 48) + res;
    }

    return res;
}

string minuss(int a[], int b[]) {
    int nho = 0;
    string res = "";
    int b_copy[8];
    int c[8] = {0,0,0,0, 0,0,0,1}; //Bit 1

    //Đổi b sang bù 2 hoặc ngược lại 
    for (int i = 0; i < 8; i++)
        if (b[i] == 0)
            b_copy[i] = 1;
        else
            b_copy[i] = 0;

    string temp = sum(b_copy, c);
    transfer(b_copy, temp);

    return sum(a,b_copy);
}

string multiply(int a[], int b[]) {
    int a_temp[8];
    int a_copy[9] = {0, 0,0,0,0, 0,0,0,0};
    int b_copy[8];
    int c[8] = {0,0,0,0, 0,0,0,1}; // bit 1
    bool flag = false;
    string res = "";

    //Sử dụng copy b sang b_copy để dịch bit không ảnh hưởng
    for (int i = 0; i < 8; i++) {
        b_copy[i] = b[i];
    }

    for (int i = 0; i < 8; i++)
        a_temp[i] = a[i];

    // Gán cờ
    if (a[0] != b[0]) 
        flag = true;

    //Đổi sang dạng bù 2 nếu 1 trong 2 số đang âm
    if (a_temp[0] == 1) {
        for (int i = 0; i < 8; i++)
        if (a_temp[i] == 0)
            a_temp[i] = 1;
        else
            a_temp[i] = 0;

        string temp = sum(a_temp, c);
        transfer(a_temp, temp);
    }

    if (b_copy[0] == 1) {
        for (int i = 0; i < 8; i++)
        if (b_copy[i] == 0)
            b_copy[i] = 1;
        else
            b_copy[i] = 0;

        string temp = sum(b_copy, c);
        transfer(b_copy, temp);
    }


    //Thực hiện phép nhân
    for (int j = 0; j < 8; j++) {
        if (b_copy[7] == 1) {
            //Phần tính tổng cộng (A+M) -> [C,A]
            int nho = 0;
            for (int i = 8; i >= 1; i--) {
                a_copy[i] = a_copy[i] + a_temp[i - 1] + nho;

                if (a_copy[i] >= 2) {
                    nho = 1;
                    a_copy[i] = a_copy[i] % 2; 
                }
                else
                    nho = 0;
            }
            a_copy[0] = nho;
        }
        //Phần dịch bit sang phải
        for (int i = 7; i >= 1;i--) //Dịch Q (hay bài này là B)
            b_copy[i] = b_copy[i - 1];
        b_copy[0] = a_copy[8];

        for (int i = 8; i >= 1; i--) //Dịch [C,A]   
            a_copy[i] = a_copy[i - 1];
        a_copy[0] = 0;
    }

    for (int i = 1; i < 9; i++)
        res = res + char(a_copy[i] + 48);
    for (int i = 0; i < 8; i++)
        res = res + char(b_copy[i] + 48);
    
    //Xử lý phần kết quả nhân
    //Đổi lại bù 2 của số đó khi âm * dương
    if (flag == true) {
        int result[16];
        transfer(result, res);

        for (int i = 0; i < 16; i++) //Đảo bit
            if (result[i] == 0)
                result[i] = 1;
            else
                result[i] = 0;
        int nho16 = 1; // Ta cần cộng thêm 1
        res = "";      // Reset lại chuỗi để chứa kết quả mới
        for (int i = 15; i >= 0; i--) {
            int kq = result[i] + nho16;
            result[i] = kq % 2;
            nho16 = kq / 2;
            res = char(result[i] + 48) + res; // Ghép dần vào chuỗi kết quả
        }
    }
    return res;
}

string divide(int a[], int b[]) {
    // 1. Kiểm tra chia cho 0
    bool allZero = true;
    for (int i = 0; i < 8; i++) if (b[i] == 1) allZero = false;
    if (allZero) return "Loi: Chia cho 0!";

    int A[8] = {0, 0, 0, 0, 0, 0, 0, 0}; 
    int Q[8], M[8];
    int c[8] = {0, 0, 0, 0, 0, 0, 0, 1}; // Bit 1 dùng để bù 2
    
    bool negativeResult = (a[0] != b[0]); //Lưu dấu
    for (int i = 0; i < 8; i++) {
        Q[i] = a[i];
        M[i] = b[i];
    }

    if (Q[0] == 1) {
        for (int i = 0; i < 8; i++) Q[i] = !Q[i];
        string temp = sum(Q, c);
        transfer(Q, temp);
    }
    if (M[0] == 1) {
        for (int i = 0; i < 8; i++) M[i] = !M[i];
        string temp = sum(M, c);
        transfer(M, temp);
    }

    for (int k = 8; k > 0; k--) {
        // --- Bước 1: Shift left [A, Q] ---
        int carry = Q[0];
        for (int i = 0; i < 7; i++) A[i] = A[i + 1];
        A[7] = carry;
        for (int i = 0; i < 7; i++) Q[i] = Q[i + 1];
        Q[7] = 0; // Tạm thời để Q0 = 0

        // --- Bước 2: A = A - M ---
        // Lưu lại giá trị cũ của A để khôi phục nếu cần
        int A_old[8];
        for (int i = 0; i < 8; i++) A_old[i] = A[i];

        string sub_res = minuss(A, M);
        transfer(A, sub_res);

        // --- Bước 3: Kiểm tra A < 0 ---
        if (A[0] == 1) { 
            // Nếu A < 0: Q0 = 0 và A = A + M (Khôi phục)
            Q[7] = 0;
            for (int i = 0; i < 8; i++) A[i] = A_old[i];
        } else {
            // Ngược lại: Q0 = 1
            Q[7] = 1;
        }
    }

    // 3. Xử lý kết quả 
    string res = "";
    if (negativeResult) {
        // Nếu kết quả âm, chuyển Q sang dạng bù 2
        int Q_neg[8];
        for (int i = 0; i < 8; i++) Q_neg[i] = !Q[i];
        string temp = sum(Q_neg, c);
        res = temp;
    } 
    else {
        for (int i = 0; i < 8; i++) res += char(Q[i] + 48);
    }

    return res;
}

int main() {
    // string bits1 = "01101111", bits2 = "11110101"; // 111 và -11

    string bits1, bits2;
    cout << "Nhap bits 1: "; cin >> bits1;
    cout << "Nhap bits 2: "; cin >> bits2;

    if (bits1.size() != 8 || bits2.size() != 8) {
        cout << "Loi: Ban phai nhap dung 8 bit!" << endl;
        return 0;
    }

    int A[8], B[8];
    transfer(A, bits1);
    transfer(B, bits2);

    int so1 = convertDecimal(A);
    int so2 = convertDecimal(B);

    // PHÉP CONG
    string kq_sum = sum(A, B);
    int temp_sum[8]; transfer(temp_sum, kq_sum);
    int val_sum = convertDecimal(temp_sum);
    
    cout << "Phep cong cua 2 day bit " << bits1 << " (" << so1 << ") va " << bits2 << " (" << so2 << ") la:" << endl;
    cout << kq_sum << " (" << val_sum << ")" << endl;
    
    // Check Overflow Phép Cộng
    if ((A[0] == 0 && B[0] == 0 && kq_sum[0] == '1') || (A[0] == 1 && B[0] == 1 && kq_sum[0] == '0')) {
        cout << "Loi: Overflow (Tran so phep cong!)" << endl;
    }
    cout << "========" << endl;


    // PHÉP TRỪ 
    string kq_sub = minuss(A, B);
    int temp_sub[8]; transfer(temp_sub, kq_sub);
    int val_sub = convertDecimal(temp_sub);

    cout << "Phep tru cua 2 day bit " << bits1 << " (" << so1 << ") va " << bits2 << " (" << so2 << ") la:" << endl;
    cout << kq_sub << " (" << val_sub << ")" << endl;

    // Check Overflow Phép Trừ
    if ((A[0] == 0 && B[0] == 1 && kq_sub[0] == '1') || (A[0] == 1 && B[0] == 0 && kq_sub[0] == '0')) {
        cout << "Loi: Overflow (Tran so phep tru!)" << endl;
    }
    cout << "========" << endl;


    // --- PHÉP NHÂN ---
    string kq_mul = multiply(A, B);
    // Tính giá trị thập phân cho 16 bit
    long long val_mul = 0;
    for (int i = 1; i < 16; i++) val_mul = (val_mul << 1) | (kq_mul[i] - '0');
    if (kq_mul[0] == '1') val_mul -= (1LL << 15);

    cout << "Phep nhan cua 2 day bit " << bits1 << " (" << so1 << ") va " << bits2 << " (" << so2 << ") la:" << endl;
    cout << kq_mul << " (" << val_mul << ")" << endl;
    cout << "========" << endl;


    //  PHEP1 CHIA
    string kq_divide = divide(A, B); 
    if (kq_divide == "Loi: Chia cho 0!") {
        cout << kq_divide << endl;
        return 0;
    }
    int temp_q[8]; transfer(temp_q, kq_divide);
    
    cout << "Phep chia cua 2 day bit " << bits1 << " (" << so1 << ") va " << bits2 << " (" << so2 << ") la:" << endl;
    if (bits1 == "10000000" && bits2 == "11111111") //Xử lý lỗi Overflow duy nhất của phép chia 8-bit (-128 / -1)
            cout << "Loi: Overflow (Tran so phep chia!)" << endl;
    else
        cout << kq_divide << " (" << convertDecimal(temp_q) << ")" << endl;
}