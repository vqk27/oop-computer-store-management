// File: quanlimaytinh.h
#ifndef QUANLIMAYTINH_H
#define QUANLIMAYTINH_H

#include <iostream>
#include <string>
#include <ctime>

using namespace std;

const int MAX = 100; // So luong toi da (mang)

// --- CLASS SAN PHAM ---
class Product {
public:
    int id;
    string name;
    double price;
    int quantity;

    void input();
    void display();
};

// --- CLASS KHACH HANG ---
class Customer {
public:
    int id;
    string name;

    void input();
    void display();
};

// --- CLASS CUA HANG (Store) ---
class Store {
private:
    Product products[MAX];
    Customer customers[MAX];
    int productCount;
    int customerCount;
    double totalRevenue;

public:
    Store(); // Constructor (Khoi tao)

    // --- HE THONG & TIEN ICH ---
    bool login(); // Chuc nang Dang nhap
    void checkLowStock(); // Canh bao hang sap het (<5)
    void exportBill(string custName, string prodName, int qty, double total); // In hoa don ra file

    // --- QUAN LY SAN PHAM ---
    void addProduct();      // Them
    void showProducts();    // Hien thi
    void findProduct();     // Tim kiem
    void sortByPrice();     // Sap xep gia
    void updateQuantity();  // Cap nhat kho
    void deleteProduct();   // Xoa

    // --- QUAN LY KHACH HANG ---
    void addCustomer();     // Them khach
    void showCustomers();   // Hien thi khach
    void findCustomer();    // Tim khach
    void deleteCustomer();  // Xoa khach

    // --- KINH DOANH ---
    void sellProduct();     // Ban hang
    void showRevenue();     // Xem doanh thu
};

#endif