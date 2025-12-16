// File: quanlimaytinh.cpp
#include "quanlimaytinh.h" 
#include <fstream>   // Thu vien ghi file
#include <iomanip>   // Thu vien can chinh cot
#include <cstdlib>   // Thu vien lenh he thong (cls)

// ================= 1. XU LY SAN PHAM (PRODUCT) =================

void Product::input() {
    cout << "Nhap ID: "; cin >> id;
    cin.ignore(); // Xoa bo nho dem tranh troi lenh
    cout << "Ten San Pham: "; getline(cin, name);
    cout << "Gia ban: "; cin >> price;
    cout << "So luong nhap: "; cin >> quantity;
}

void Product::display() {
    // In theo cot cho dep
    cout << "ID: " << left << setw(5) << id 
         << "| Ten: " << left << setw(20) << name 
         << "| Gia: " << left << setw(10) << (size_t)price 
         << "| SL: " << quantity << endl;
}

// ================= 2. XU LY KHACH HANG (CUSTOMER) =================

void Customer::input() {
    cout << "Nhap ID Khach: "; cin >> id;
    cin.ignore();
    cout << "Ten Khach Hang: "; getline(cin, name);
}

void Customer::display() {
    cout << "ID: " << left << setw(5) << id << "| Ten: " << name << endl;
}

// ================= 3. XU LY CUA HANG (STORE) =================

// Constructor (Khoi tao)
Store::Store() {
    productCount = 0;
    customerCount = 0;
    totalRevenue = 0;
}

// --- QUAN LY SAN PHAM (CORE FEATURES) ---

void Store::addProduct() {
    if(productCount < MAX) {
        products[productCount].input();
        productCount++;
        cout << "Them san pham thanh cong!\n";
    } else cout << "Kho da day, khong the them!\n";
}

void Store::showProducts() {
    cout << "\n--- KHO HANG HIEN TAI ---\n";
    if(productCount == 0) cout << "Kho dang trong.\n";
    for(int i=0; i<productCount; i++) products[i].display();
    cout << "-------------------------\n";
    
    // Goi ham canh bao (Ham nay nam o cuoi file)
    checkLowStock(); 
}

void Store::findProduct() {
    int id; cout << "Nhap ID can tim: "; cin >> id;
    for(int i=0; i<productCount; i++) {
        if(products[i].id == id) { 
            products[i].display(); 
            return; 
        }
    }
    cout << "Khong tim thay san pham!\n";
}

void Store::sortByPrice() {
    for(int i=0; i<productCount-1; i++)
        for(int j=i+1; j<productCount; j++)
            if(products[i].price > products[j].price)
                swap(products[i], products[j]);
    cout << "Da sap xep danh sach theo gia tang dan!\n";
}

void Store::updateQuantity() {
    int id, q; cout << "Nhap ID san pham: "; cin >> id;
    for(int i=0; i<productCount; i++) {
        if(products[i].id == id) {
            cout << "Nhap so luong moi: "; cin >> q;
            products[i].quantity = q;
            cout << "Cap nhat thanh cong!\n";
            return;
        }
    }
    cout << "Khong tim thay!\n";
}

void Store::deleteProduct() {
    int id; cout << "Nhap ID can xoa: "; cin >> id;
    for(int i=0; i<productCount; i++) {
        if(products[i].id == id) {
            for(int j=i; j<productCount-1; j++) products[j] = products[j+1];
            productCount--;
            cout << "Da xoa san pham khoi he thong!\n";
            return;
        }
    }
    cout << "Khong tim thay!\n";
}

// --- QUAN LY KHACH HANG ---

void Store::addCustomer() {
    if(customerCount < MAX) {
        customers[customerCount].input();
        customerCount++;
        cout << "Them khach hang thanh cong!\n";
    }
}

void Store::showCustomers() {
    cout << "\n--- DANH SACH KHACH HANG ---\n";
    for(int i=0; i<customerCount; i++) customers[i].display();
}

void Store::findCustomer() {
    int id; cout << "Nhap ID khach: "; cin >> id;
    for(int i=0; i<customerCount; i++) {
        if(customers[i].id == id) { customers[i].display(); return; }
    }
    cout << "Khong tim thay!\n";
}

void Store::deleteCustomer() {
    int id; cout << "Nhap ID xoa: "; cin >> id;
    for(int i=0; i<customerCount; i++) {
        if(customers[i].id == id) {
            for(int j=i; j<customerCount-1; j++) customers[j] = customers[j+1];
            customerCount--;
            cout << "Da xoa khach hang!\n";
            return;
        }
    }
    cout << "Khong tim thay!\n";
}

// --- BAN HANG & DOANH THU ---

void Store::sellProduct() {
    int id, q; 
    string cName;
    
    cout << "\n--- GIAO DIEN BAN HANG ---\n";
    cout << "Nhap ID san pham khach mua: "; cin >> id;
    
    for(int i=0; i<productCount; i++) {
        if(products[i].id == id) {
            cout << "San pham: " << products[i].name << " | Gia: " << (size_t)products[i].price 
                 << " | Ton kho: " << products[i].quantity << endl;
            
            cout << "Nhap ten khach (de in hoa don): "; 
            cin.ignore(); getline(cin, cName);
            
            cout << "Nhap so luong mua: "; cin >> q;
            
            if(products[i].quantity >= q) {
                // Tru kho va tinh tien
                products[i].quantity -= q;
                double total = q * products[i].price;
                totalRevenue += total;
                
                cout << "\n[THANH CONG] Tong thanh toan: " << (size_t)total << " VND\n";
                
                // Goi ham in hoa don (Ham nay nam o cuoi file)
                exportBill(cName, products[i].name, q, total);
            } else {
                cout << "[LOI] So luong trong kho khong du!\n";
            }
            return;
        }
    }
    cout << "Khong tim thay san pham co ID nay!\n";
}

void Store::showRevenue() {
    cout << "\n----------------------------------\n";
    cout << " TONG DOANH THU: " << (size_t)totalRevenue << " VND\n";
    cout << "----------------------------------\n";
}

// =================================================================
//     CAC CHUC NANG HE THONG & TIEN ICH (CHUYEN XUONG DUOI)
// =================================================================

// 1. Chuc nang DANG NHAP (Login)
bool Store::login() {
    string pass;
    system("cls"); // Xoa sach man hinh console
    cout << "\n====================================\n";
    cout << "   HE THONG QUAN LY CUA HANG MAY TINH\n";
    cout << "====================================\n";
    
    int dem = 0;
    while(dem < 3) {
        cout << "Vui long dang nhap (Mat khau: admin123): "; 
        cin >> pass;
        if(pass == "admin123") {
            cout << "\n[OK] Dang nhap thanh cong!\n";
            cout << "Dang tai du lieu... Nhan Enter de bat dau.";
            cin.ignore(); cin.get();
            return true;
        } else {
            cout << "Sai mat khau! Vui long thu lai.\n";
            dem++;
        }
    }
    cout << "Nhap sai qua 3 lan. Chuong trinh tu dong thoat.\n";
    return false;
}

// 2. Canh bao het hang (Low Stock Alert)
void Store::checkLowStock() {
    for(int i=0; i<productCount; i++) {
        if(products[i].quantity < 5) {
            // \033[1;31m la ma mau Do, \033[0m la Reset mau
            cout << "\033[1;31m[CANH BAO] San pham '" << products[i].name 
                 << "' sap het hang (Con: " << products[i].quantity << ")!\033[0m\n";
        }
    }
}

// 3. In hoa don ra file (Export Bill)
void Store::exportBill(string custName, string prodName, int qty, double total) {
    ofstream file("hoadon.txt", ios::app); // Mo file o che do ghi noi tiep (append)
    if(file.is_open()) {
        time_t now = time(0);
        char* dt = ctime(&now); // Lay thoi gian hien tai
        
        file << "--------------------------------\n";
        file << "HOA DON BAN LE - " << dt;
        file << "Khach hang: " << custName << endl;
        file << "San pham:   " << prodName << endl;
        file << "So luong:   " << qty << endl;
        file << "THANH TIEN: " << (size_t)total << " VND" << endl;
        file << "--------------------------------\n\n";
        
        file.close();
        cout << "(Da luu hoa don vao file 'hoadon.txt')\n";
    } else {
        cout << "Loi: Khong the ghi file hoa don!\n";
    }
}