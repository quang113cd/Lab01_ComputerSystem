#include <iostream>
#include <string>
#include <cstring>
#include <math.h>
using namespace std;

string convertBinary(int x) {
    string res = "";
    
    for (int i = 31; i >= 0; i--) {
        // Em sẽ dịch bit thứ i ra cuối, rồi em sẽ AND với 1 để lấy giá trị (0 hoặc 1)
        int bit = (x >> i) & 1; 
        
        res += char(bit + 48); 
    }

    return res;
}

int convertDemical(int A[]) {
    int res = 0, index = 0;
    for (int i = 0; i < 32; i++) {
        res = (res << 1) | A[i]; //Dịch biến kết quả qua trái 1 đơn vị, Lấp A[i] vào khoảng trống kết quả result
    }
    return res;
}

int main() {
    // Bai tap 1.1
    int x;
    cout << "====Bai tap 1.1====\n";
    cout << "Nhap vao x: ";  cin >> x;
    cout << "Day nhi phan la: " << convertBinary(x) << endl;

    // Bai tap 1.2
    int A[32] = {1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,0, 1,1,1,1};    
    cout << "====Bai tap 1.2====\n" << "Day nhi phan la: "; 
    for (int i = 0; i < 32; i++)
        cout << A[i];
    cout << endl << "So o dang thap phan la: " << convertDemical(A);
}   
