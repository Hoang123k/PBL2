#pragma once

#include <iostream>
#include <string>
#include "qlncc.h"
#include "menu.h"
#include "transfer.h"

inline void NCC_function(qlncc &ql, int choice)
{
    int subChoice = -1;

    switch (choice)
    {
    case 1:
        clear_display();
        ql.show();
        break;

    case 2:
    {
        clear_display();
        string ma;
        cout << "Nhập mã nhà cung cấp mới: ";
        getline(cin, ma);
        while (true)
        {
            ma = toUpperString(ma);
            if (ql.get_index_mancc(ma) == -1)
                break;
            cout << "Mã nhà cung cấp đã tồn tại" << endl;
            cout << "Nhập lại mã nhà cung cấp mới: ";
            getline(cin, ma);
        }
        ql.add(ma);
        break;
    }

    case 3:
        clear_display();
        ql.update();
        break;

    case 4:
        clear_display();
        while (true)
        {
            clear_display();
            menu_NCC_Sort();
            if (!readInt("Nhập lựa chọn sắp xếp: ", subChoice))
            {
                stop_display();
                continue;
            }

            switch (subChoice)
            {
            case 1:
                ql.sortByMaNCC(ql.getql_ncc(), 0, static_cast<int>(ql.getql_ncc().Size()) - 1);
                break;
            case 2:
                ql.sortByTenNCC(ql.getql_ncc(), 0, static_cast<int>(ql.getql_ncc().Size()) - 1);
                break;
            case 3:
                ql.sortByLoaiNCC(ql.getql_ncc(), 0, static_cast<int>(ql.getql_ncc().Size()) - 1);
                break;
            case 0:
                return;
            default:
                cout << "[lỗi] Lựa chọn không hợp lệ.\n";
                return;
            }
            clear_display();
            ql.show();
            break;
        }
        break;

    case 5:
        clear_display();
        while (true)
        {
            menu_NCC_Search();
            if (!readInt("Nhập lựa chọn tìm kiếm: ", subChoice))
            {
                stop_display();
                continue;
            }

            switch (subChoice)
            {
            case 1:
            {
                clear_display();
                string ma;
                cout << "Nhập từ khóa có trong mã nhà cung cấp cần tìm: ";
                getline(cin, ma);
                ql.searchByMaNCC(ma);
                break;
            }
            case 2:
            {
                clear_display();
                string ten;
                cout << "Nhập từ khóa có trong tên nhà cung cấp cần tìm: ";
                getline(cin, ten);
                ql.searchByTenNCC(ten);
                break;
            }
            case 3:
            {
                clear_display();
                string loai;
                cout << "Nhập từ khóa của loại nhà cung cấp cần tìm: ";
                getline(cin, loai);
                ql.searchByLoaiNCC(loai);
                break;
            }
            case 0:
                return;
            default:
                cout << "[Lỗi]Lựa chọn tìm kiếm không hợp lệ.\n";
                return;
            }
            // ql.show();
            break;
        }
        break;

    case 6:
    {
        clear_display();
        string ma;
        cout << "Nhập mã nhà cung cấp cần xóa: ";
        getline(cin, ma);
        ql.deleteByMaNCC(ma);
        break;
    }

    case 7:
        clear_display();
        luufile(ql, "Data\\ncc.txt");
        break;
    case 0:
    {
        char luu;
        cout << "Ban co muon luu nhung thay doi vao file truoc khi thoat? (Y/N): ";
        cin >> luu;
        cin.ignore();
        if (toupper(luu) == 'Y')
        {
            luufile(ql, "Data\\ncc.txt");
        }
        return;
    }
    default:
        cout << "[Lỗi] Lựa chọn không hợp lệ.\n";
        break;
    }
}