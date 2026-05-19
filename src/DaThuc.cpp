#include "DaThuc.h"

#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm> // max
#include <cctype>    // isspace

using namespace std;

// ===============================================================================
// HẰNG SỐ NỘI BỘ
// ===============================================================================

static constexpr double EPS = 1e-9; // Ngưỡng coi hệ số bằng 0

// ===============================================================================
// HÀM HỖ TRỢ NỘI BỘ (static — không xuất ra ngoài file)
// ===============================================================================

/* Hàm: readInt_NonNeg
 * Giải thuật: 1. Đọc cả dòng bằng getline.
 *             2. Parse thành int bằng stoi; kiểm tra không ký tự thừa.
 *             3. Kiểm tra giá trị >= 0.
 *             4. Nếu thất bại: thông báo và lặp lại.
 * Input     : prompt — chuỗi nhắc nhập (const char*)
 * Output    : int >= 0 hợp lệ (0 nếu EOF)
 */
static int readInt_NonNeg(const char* prompt)
{
    int value = 0;
    string line;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, line))
        {
            if (cin.eof()) throw runtime_error ("Loi doc du lieu (EOF).");
            cin.clear();
            continue;
        }

        bool ok = false;
        try
        {
            size_t pos = 0;
            long long tmp = stoll(line, &pos);
            while (pos < line.size() && isspace((unsigned char)line[pos]))
                ++pos;
            if (pos == line.size() && !line.empty() && tmp >= 0)
            {
                value = static_cast<int>(tmp);
                ok = true;
            }
        }
        catch (...) { ok = false; }

        if (ok) break;
        cout << "  [!] Vui long nhap so nguyen khong am.\n";
    }
    return value;
}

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
            if (cin.eof()) throw runtime_error ("Loi doc du lieu (EOF).");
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

/* Hàm: format
 * Giải thuật: 1. Làm tròn x đến 4 chữ số thập phân.
 *             2. Nếu |x| < EPS thì coi là 0 (tránh hiển thị -0 hay 1e-10).
 * Input     : x — giá trị double cần chuẩn hoá
 * Output    : double đã làm tròn và loại bỏ nhiễu số nhỏ
 */
static double format(double x)
{
    x = round(x * 10000.0) / 10000.0;
    if (fabs(x) < EPS)
        x = 0.0;
    return x;
}

// ===============================================================================
// HELPER RIÊNG CỦA LỚP
// ===============================================================================

/* Phương thức: rutGon
 * Giải thuật: Lặp xóa phần tử cuối của heSo khi hệ số bậc cao nhất < EPS,
 *             giữ lại ít nhất 1 phần tử (đa thức hằng 0).
 * Input     : Không có (thao tác trực tiếp trên heSo)
 * Output    : Không có (heSo được rút gọn tại chỗ)
 */
void DaThuc::rutGon()
{
    while (heSo.size() > 1 && fabs(heSo.back()) < EPS)
        heSo.pop_back();
}

// ===============================================================================
// THIẾT LẬP
// ===============================================================================

/* Hàm tạo: DaThuc
 * Giải thuật: Tạo vector heSo gồm (bac+1) phần tử, tất cả = 0.
 *             Nếu bac < 0 thì coi là bậc 0 (đa thức hằng).
 * Input     : bac — bậc của đa thức (mặc định 0)
 * Output    : Không có
 */
DaThuc::DaThuc(int bac)
    : heSo(max(bac, 0) + 1, 0.0)
{}

// ===============================================================================
// GETTER
// ===============================================================================

/* Phương thức: getBac
 * Giải thuật: Trả về chỉ số cuối của heSo, tức bậc thực sự sau khi rút gọn.
 * Input     : Không có
 * Output    : int — bậc của đa thức (>= 0)
 */
int DaThuc::getBac() const
{
    return static_cast<int>(heSo.size()) - 1;
}

// ===============================================================================
// NHẬP / XUẤT
// ===============================================================================

/* Hàm bạn: operator>>
 * Giải thuật: 1. Đọc bậc (>= 0) bằng readInt_NonNeg.
 *             2. Resize heSo về đúng kích thước (bac+1).
 *             3. Lần lượt đọc hệ số từ bậc cao xuống bậc 0.
 *             4. Gọi rutGon() để loại hệ số 0 đầu thừa.
 * Input     : in — luồng nhập (istream&)
 *             dt — đa thức cần gán (DaThuc&)
 * Output    : istream& để hỗ trợ chuỗi nhập
 */
istream& operator>>(istream& in, DaThuc& dt)
{
    int bac = readInt_NonNeg("  Nhap bac da thuc (>= 0): ");
    dt.heSo.assign(bac + 1, 0.0);

    for (int i = bac; i >= 0; --i)
    {
        // Xây dựng prompt không dùng sprintf
        string prompt = "  Nhap he so x^" + to_string(i) + ": ";
        dt.heSo[i] = readDouble(prompt.c_str());
    }

    dt.rutGon();
    return in;
}

/* Hàm bạn: operator<<
 * Giải thuật: Duyệt từ bậc cao xuống bậc 0:
 *             1. Bỏ qua hệ số = 0.
 *             2. Hạng đầu tiên: in dấu '-' nếu âm, rồi in |hệ số| nếu != 1
 *                (trừ bậc 0 luôn in giá trị), rồi in phần biến.
 *             3. Hạng tiếp theo: in " + " hoặc " - ", rồi in |hệ số| nếu != 1
 *                (trừ bậc 0), rồi in phần biến.
 *             4. Nếu đa thức = 0: in "0".
 * Input     : out — luồng xuất (ostream&)
 *             dt  — đa thức cần in (const DaThuc&)
 * Output    : ostream& để hỗ trợ chuỗi xuất
 */
ostream& operator<<(ostream& out, const DaThuc& dt)
{
    bool daIn = false;

    for (int i = static_cast<int>(dt.heSo.size()) - 1; i >= 0; --i)
    {
        double hs = dt.heSo[i];
        if (fabs(hs) < EPS) continue;

        // ── Dấu và hệ số ──────────────────────────────────────────────
        if (!daIn)
        {
            // Hạng đầu tiên
            if (hs < 0) out << '-';
            // In |hs| nếu: bậc 0 (hằng số), hoặc |hs| != 1
            if (i == 0 || fabs(fabs(hs) - 1.0) >= EPS)
                out << format(fabs(hs));
        }
        else
        {
            // Hạng sau
            out << (hs < 0 ? " - " : " + ");
            if (i == 0 || fabs(fabs(hs) - 1.0) >= EPS)
                out << format(fabs(hs));
        }

        // ── Phần biến x^i ─────────────────────────────────────────────
        if      (i == 1) out << 'x';
        else if (i >  1) out << "x^" << i;
        // i == 0: không in phần biến

        daIn = true;
    }

    if (!daIn) out << 0;
    return out;
}

// ===============================================================================
// TÍNH TOÁN
// ===============================================================================

/* Phương thức: tinhGiaTri
 * Giải thuật: Dùng giải thuật Horner để tính nhanh, tránh lũy thừa:
 *             P(x) = (...((an)*x + a(n-1))*x + ... + a1)*x + a0
 *             Duyệt từ hệ số bậc cao nhất xuống bậc 0.
 * Input     : x — giá trị cần tính (double)
 * Output    : double — giá trị P(x)
 */
double DaThuc::tinhGiaTri(double x) const
{
    double result = 0.0;
    for (int i = static_cast<int>(heSo.size()) - 1; i >= 0; --i)
        result = result * x + heSo[i];
    return format(result);
}

/* Phương thức: operator+
 * Giải thuật: 1. Tạo result bậc max(bậcA, bậcB).
 *             2. Cộng từng hệ số của A vào result.
 *             3. Cộng từng hệ số của B vào result.
 *             4. Gọi rutGon() (hệ số đầu có thể triệt tiêu).
 * Input     : b — đa thức cộng vào (const DaThuc&)
 * Output    : DaThuc mới là tổng (đã rút gọn)
 */
DaThuc DaThuc::operator+(const DaThuc& b) const
{
    int m = static_cast<int>(heSo.size());
    int n = static_cast<int>(b.heSo.size());
    DaThuc result(max(m, n) - 1);

    for (int i = 0; i < m; ++i) result.heSo[i] += heSo[i];
    for (int j = 0; j < n; ++j) result.heSo[j] += b.heSo[j];

    result.rutGon();
    return result;
}

/* Phương thức: operator-
 * Giải thuật: 1. Tạo result bậc max(bậcA, bậcB).
 *             2. Cộng từng hệ số của A vào result.
 *             3. Trừ từng hệ số của B khỏi result.
 *             4. Gọi rutGon() (hệ số đầu có thể triệt tiêu).
 * Input     : b — đa thức bị trừ (const DaThuc&)
 * Output    : DaThuc mới là hiệu (đã rút gọn)
 */
DaThuc DaThuc::operator-(const DaThuc& b) const
{
    int m = static_cast<int>(heSo.size());
    int n = static_cast<int>(b.heSo.size());
    DaThuc result(max(m, n) - 1);

    for (int i = 0; i < m; ++i) result.heSo[i] += heSo[i];
    for (int j = 0; j < n; ++j) result.heSo[j] -= b.heSo[j];

    result.rutGon();
    return result;
}

/* Phương thức: operator*
 * Giải thuật: 1. Tạo result bậc (bậcA + bậcB).
 *             2. Với mỗi cặp (i, j): result.heSo[i+j] += heSo[i] * b.heSo[j].
 *             3. Gọi rutGon().
 * Input     : b — đa thức nhân với (const DaThuc&)
 * Output    : DaThuc mới là tích (đã rút gọn)
 */
DaThuc DaThuc::operator*(const DaThuc& b) const
{
    int m = static_cast<int>(heSo.size());
    int n = static_cast<int>(b.heSo.size());
    DaThuc result(m + n - 2); // bậc kết quả = (m-1) + (n-1)

    for (int i = 0; i < m; ++i)
    {
        if (fabs(heSo[i]) < EPS) continue;
        for (int j = 0; j < n; ++j)
            result.heSo[i + j] += heSo[i] * b.heSo[j];
    }

    result.rutGon();
    return result;
}
