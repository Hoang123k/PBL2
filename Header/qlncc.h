#pragma once
#include "Ncc.h"
#include "MyVector.h"
#include <memory>
#include <string>

class qlncc
{
    int soluong_ncc;
    MyVector<std::unique_ptr<Ncc>> ql_ncc;
public:
    bool sort_ma = 0;
    bool save_Ncc = 1;
    qlncc();
    ~qlncc();

    friend void docfile(qlncc &ql, const std::string &filename);
    friend void luufile(qlncc &ql, const std::string &filename);
    void show() const;

    // Getter
    int& getsoluongncc();
    MyVector<std::unique_ptr<Ncc>>& getql_ncc();

    // Setter
    void setsoluongncc(const int& sl);

    int get_index_mancc(const std::string& ma) const ;
    // Them
    void add(const std::string&);

    // Update
    void update();

    // sort
    void sortByMaNCC(MyVector<std::unique_ptr<Ncc>> &list_ncc, int low, int high);
    void sortByTenNCC(MyVector<std::unique_ptr<Ncc>> &list_ncc, int low, int high);
    void sortByLoaiNCC(MyVector<std::unique_ptr<Ncc>> &list_ncc, int low, int high);
    // search
    void searchByMaNCC(const std::string &ma) const;
    void searchByTenNCC(const std::string &ten) const;
    void searchByLoaiNCC(const std::string &loai) const;
    // delete
    void deleteByMaNCC(const std::string &ma);


  
};