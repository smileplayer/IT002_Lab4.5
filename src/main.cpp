#include <iostream>
#include <string>
#include <cmath>
#include "DaThuc.h"

using namespace std;

/* Hàm: readDouble
 * Giải thuật: 1. Đọc cả dòng bằng getline.
 *             2. Parse thành double bằng stod; kiểm tra không ký tự thừa.
 *             3. Nếu thất bại: thông báo và lặp lại.
 * Input     : prompt — chuỗi nhắc nhập (const char*)
 * Output    : double hợp lệ (0.0 nếu EOF)
 */
static double readDouble(const char* prompt)
{
    double value = 0.0;
    string line;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, line))
        {
            if (cin.eof()) throw runtime_error("Loi doc du lieu (EOF).");
            cin.clear();
            continue;
        }

        bool ok = false;
        try
        {
            size_t pos = 0;
            value = stod(line, &pos);
            while (pos < line.size() && isspace((unsigned char)line[pos]))
                ++pos;
            ok = (pos == line.size() && !line.empty());
        }
        catch (...) { ok = false; }

        if (ok) break;
        cout << "  [!] Vui long nhap so thuc hop le.\n";
    }
    return value;
}

int main()
{
    DaThuc a, b;
    try
    {
        cout << "Nhap da thuc A:\n";
        cin >> a;
        cout << "Nhap da thuc B:\n";
        cin >> b;
    }
    catch (const runtime_error& e)
    {
        cout << "\n  [!] " << e.what() << endl;
        return 1;
    }


    cout << "\n=== THONG TIN DA THUC ===\n"
         << "  A(x) = " << a << "\n"
         << "  B(x) = " << b << "\n";

    cout << "\n=== TINH TOAN ===\n"
         << "  A(x) + B(x) = " << (a + b) << "\n"
         << "  A(x) - B(x) = " << (a - b) << "\n"
         << "  A(x) * B(x) = " << (a * b) << "\n";

    cout << "\n=== TINH GIA TRI TAI x ===\n";
    double x;
    try
    {
        x = readDouble("Nhap gia tri cua x: ");
    }
    catch (const runtime_error& e)
    {
        cout << "\n  [!] " << e.what() << endl;
        return 1;
    }
    cout << "  A(" << x << ")  = " << a.tinhGiaTri(x) << "\n"
         << "  B(" << x << ")  = " << b.tinhGiaTri(x) << "\n";

    return 0;
}
