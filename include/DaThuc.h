#ifndef DATHUC_H
#define DATHUC_H

#include <iostream>
#include <vector>

class DaThuc
{
private:
    std::vector<double> heSo; // heSo[i] = hệ số của x^i

    void rutGon(); // Loại hệ số 0 ở bậc cao — chỉ dùng nội bộ

public:
    // === THIẾT LẬP ============================================================

    explicit DaThuc(int bac = 0); // Tạo đa thức bậc bac, mọi hệ số = 0

    // === GETTER ===============================================================

    int getBac() const; // Trả về bậc thực sự của đa thức

    // === NHẬP / XUẤT ==========================================================

    friend std::istream& operator>>(std::istream& in, DaThuc& dt); // Nhập bậc và các hệ số từ bàn phím
    friend std::ostream& operator<<(std::ostream& out, const DaThuc& dt); // In đa thức dạng chuẩn

    // === TÍNH TOÁN ============================================================

    double tinhGiaTri(double x) const; // Tính giá trị đa thức tại x (giải thuật Horner)

    DaThuc operator+(const DaThuc& b) const; // Cộng hai đa thức
    DaThuc operator-(const DaThuc& b) const; // Trừ hai đa thức
    DaThuc operator*(const DaThuc& b) const; // Nhân hai đa thức
};

#endif // DATHUC_H
