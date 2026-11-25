#pragma once
#include "Hanghoa.h"
#include "MyVector.h"
#include <memory>
#include <string>

class Kho {
private:
    int soluonghang;
    MyVector<std::unique_ptr<Hanghoa>> kho;
public:
    bool save_kho = 1;
    bool sort_Ma = 0;
    Kho();
    ~Kho();

    // GETTER
    int& getsoluonghang()  ;
    MyVector<std::unique_ptr<Hanghoa>>& getkho()  ;

    // SETTER
    void setsoluonghang(const int&);

    // Tinh thanh tien
    void thanhtien();
    long long tongtien() const;
    // canh bao 
    void canhbao_sl();

    friend void docfile(Kho& k, const std::string& filename);
    friend void luufile(Kho& k, const std::string& filename);
    void show() const;
    // Them
    void add(const std::string&);
    bool check_ma(const std::string);
    bool check_ten(const std::string);
    // update
    void update();

    // sort
    void sortByMaHang(MyVector<std::unique_ptr<Hanghoa>>& kho, int low, int high);
    void sortByTenHang(MyVector<std::unique_ptr<Hanghoa>>& kho, int low, int high);
    void sortByLoaiHang(MyVector<std::unique_ptr<Hanghoa>>& kho, int low, int high);
    void sortByDonViTinh(MyVector<std::unique_ptr<Hanghoa>>& kho, int low, int high);
    void sortBySoLuong(MyVector<std::unique_ptr<Hanghoa>>& kho, int low, int high);
    void sortByDonGia(MyVector<std::unique_ptr<Hanghoa>>& kho, int low, int high);
    // search
    int  searchByMaHang(const std::string& ma) const;
    void searchByTenHang(const std::string& ten) const;
    void searchByLoaiHang(const std::string& loai) const;
    void searchByDonViTinh(const std::string& donvitinh) const;
    // delete
    void deleteByMaHang(const std::string& mahang);
};