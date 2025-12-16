// File: mainquanlimaytinh.cpp
#include <iostream>
#include "quanlimaytinh.h" // Ket noi voi file header

using namespace std;

int main() {
    Store s; // Tao doi tuong Cua Hang

    // 1. Yeu cau DANG NHAP dau tien
    // Neu dang nhap that bai -> tat chuong trinh luon
    if(s.login() == false) {
        return 0; 
    }

    // 2. Hien thi MENU CHINH
    int chon;
    do {
        cout << "\n===== QUAN LY CUA HANG MAY TINH =====\n";
        cout << "1. Quan ly San Pham (Kho hang)\n";
        cout << "2. Quan ly Khach Hang\n";
        cout << "3. Ban Hang (Xuat hoa don)\n";
        cout << "4. Thong ke Doanh Thu\n";
        cout << "0. Thoat chuong trinh\n";
        cout << "=====================================\n";
        cout << "Nhap lua chon cua ban: "; 
        cin >> chon;

        // --- MENU CON 1: SAN PHAM ---
        if (chon == 1) {
            int c;
            do {
                cout << "\n   >>> QUAN LY SAN PHAM <<<\n";
                cout << "   1. Hien thi danh sach & Kiem tra kho\n";
                cout << "   2. Them san pham moi\n";
                cout << "   3. Tim kiem san pham\n";
                cout << "   4. Sap xep theo gia\n";
                cout << "   5. Cap nhat so luong ton\n";
                cout << "   6. Xoa san pham\n";
                cout << "   0. Quay lai menu chinh\n";
                cout << "   Chon: "; cin >> c;
                
                if(c==1) s.showProducts();
                if(c==2) s.addProduct();
                if(c==3) s.findProduct();
                if(c==4) s.sortByPrice();
                if(c==5) s.updateQuantity();
                if(c==6) s.deleteProduct();
            } while(c!=0);
        }
        // --- MENU CON 2: KHACH HANG ---
        else if (chon == 2) {
            int c;
            do {
                cout << "\n   >>> QUAN LY KHACH HANG <<<\n";
                cout << "   1. Hien thi danh sach\n";
                cout << "   2. Them khach hang moi\n";
                cout << "   3. Tim kiem khach hang\n";
                cout << "   4. Xoa khach hang\n";
                cout << "   0. Quay lai menu chinh\n";
                cout << "   Chon: "; cin >> c;
                
                if(c==1) s.showCustomers();
                if(c==2) s.addCustomer();
                if(c==3) s.findCustomer();
                if(c==4) s.deleteCustomer();
            } while(c!=0);
        }
        // --- MENU CON 3 & 4: BAN HANG & DOANH THU ---
        else if (chon == 3) {
            s.sellProduct();
        }
        else if (chon == 4) {
            s.showRevenue();
        }

    } while(chon != 0); // Nhap 0 de thoat vong lap

    cout << "\nCam on ban da su dung phan mem!\n";
    return 0;
}