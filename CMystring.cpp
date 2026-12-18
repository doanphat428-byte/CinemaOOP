#include"CMyString.h"
// Thay thế std::MyStrLen: đếm số ký tự trước '\0'
int CMyString::MyStrLen(const char* str) {
	if (str == nullptr) {
		return 0;
	}
	int len = 0;
	while (str[len] != '\0') {
		++len;
	}
	return len;
}

// Thay thế std::MyStrCpy: sao chép từng ký tự từ src sang dest
char* CMyString::MyStrCpy(char* dest, const char* src) {
	if (dest == nullptr || src == nullptr) {
		return dest;
	}
	int i = 0;
	while (src[i] != '\0') {
		dest[i] = src[i];
		++i;
	}
	dest[i] = '\0'; // Bắt buộc gán ký tự kết thúc chuỗi ở cuối
	return dest;
}
// thay thế strcat, sao chep chuôĩ từ vị trí cuối của mảng truyền vào
char* CMyString::MyStrCat(char* dest, const char* src) {
	if (dest == nullptr || src == nullptr) {
		return dest;
	}
	int destLen = MyStrLen(dest);
	int i = 0;
	while (src[i] != '\0') {
		dest[destLen + i] = src[i];
		++i;
	}
	dest[destLen + i] = '\0'; // Bắt buộc gán ký tự kết thúc chuỗi ở cuối
	return dest;
}
//so sánh 2 chuỗi theo thứ tự chữ cái từ đầu tới cuối, nếu nhỏ hơn thì trả về -1, lớn hơn thì trả về 1, bằng thì trả về 0
int CMyString::MyStrCmp(const char* str1, const char* str2) {
	if (str1 == nullptr && str2 == nullptr) {
		return 0; // Hai chuỗi đều rỗng
	}
	if (str1 == nullptr) {
		return -1; // Chuỗi 1 rỗng, chuỗi 2 không rỗng
	}
	if (str2 == nullptr) {
		return 1; // Chuỗi 2 rỗng, chuỗi 1 không rỗng
	}
	int i = 0;
	while (str1[i] != '\0' && str2[i] != '\0') {
		if (str1[i] < str2[i]) {
			return -1; // Chuỗi 1 nhỏ hơn chuỗi 2
		}
		else if (str1[i] > str2[i]) {
			return 1; // Chuỗi 1 lớn hơn chuỗi 2
		}
		++i;
	}
	if (str1[i] == '\0' && str2[i] == '\0') {
		return 0; // Hai chuỗi bằng nhau
	}
	else if (str1[i] == '\0') {
		return -1; // Chuỗi 1 ngắn hơn chuỗi 2
	}
	else {
		return 1; // Chuỗi 2 ngắn hơn chuỗi 1
	}
}
//hàm khởi tạo mặc định
CMyString::CMyString() {
	m_pData = new char[10];
	m_pData[0]='\0';
	m_nLength = 0;
}
//hàm tạo sao chép từ chuỗi
CMyString::CMyString(const char* str) {
	m_pData = nullptr;
	m_nLength = 0;
	if (str == nullptr) {
		m_pData = new char[1];
		m_pData[0] = '\0';
		m_nLength = 0;
	}
	else {
		m_nLength = MyStrLen(str);
		m_pData = new char[m_nLength + 1];
		MyStrCpy(m_pData, str);
	}
}
//hàm tạo sao chép từ đối tượng
CMyString::CMyString(const CMyString& other) {
	m_pData = nullptr;
	m_nLength = other.m_nLength;
	m_pData = new char[m_nLength + 1];

	MyStrCpy(m_pData, other.m_pData);
}
//hàm hủy
CMyString::~CMyString() {
	delete[] m_pData;
	m_pData = nullptr;
	m_nLength = 0;
}
//toán tử gán bằng từ đối tượng, nhớ delete vùng nhớ cũ
CMyString& CMyString::operator=(const CMyString& other) {
	if (this == &other) {
		return *this;
	}
	char* newData = new char[other.m_nLength + 1];
	MyStrCpy(newData, other.m_pData);

	delete[] m_pData;
	m_pData = newData;
	m_nLength = other.m_nLength;
	return *this;
}
//toán tử gán bằng từ chuỗi, nhớ delete vùng nhớ cũ
CMyString& CMyString::operator=(const char* str) {
	if (str == nullptr) {
		char* newData = new char[1];
		newData[0] = '\0';
		delete[]m_pData;
		m_pData = newData;
		m_nLength = 0;
		return *this;
	}
	if (m_pData == str) {
		return *this;
	}
	int len = MyStrLen(str);
	char* newData = new char[len + 1];
	MyStrCpy(newData, str);
	delete[]m_pData;

	m_pData = newData;
	m_nLength = len;
	return *this;
}
//toán tử cộng 2 chuỗi, trả về đối tượng mới
CMyString CMyString::operator+(const CMyString& other) const {
	char* newData = new char[m_nLength + other.m_nLength+1];
	MyStrCpy(newData, m_pData);
	MyStrCat(newData, other.m_pData);
	CMyString result(newData);
	delete []newData;
	return result;
}
//toán tử cộng trực tiếp vào đối tượng hiện tại
CMyString& CMyString::operator+=(const CMyString& other) {
	int totallen = m_nLength + other.m_nLength;
	char* newData = new char[totallen + 1];
	MyStrCpy(newData, m_pData);
	MyStrCat(newData, other.m_pData);
	m_nLength = totallen;
	delete[]m_pData;
	m_pData = newData;
	return*this;
}
//toán tử cộng chuỗi với đối tượng
CMyString operator+	(const char* lhs, const CMyString& rhs) {
	CMyString result(lhs);
	return result + rhs;
}
//tóan tử truy xuất dữ liệu, có thể thay đỏi dữ liệu tại vị trí index
char& CMyString::operator[](int index) {
	if (index < 0 || index >= m_nLength) {
		throw std::out_of_range("CMyString co chi so truy cap ngoai pham vi!");
	}
	return m_pData[index];
}
//toán tử truy xuất dữ liệu, không thể thay đổi giá trị dữ liệu tại vị trí index
const char& CMyString::operator[](int index) const {
	if (index < 0 || index >= m_nLength) {
		throw std::out_of_range("CMyString co chi so truy cap ngoai pham vi!");
	}
	return m_pData[index];
}
//toán tử so sánh ==
bool CMyString::operator==(const CMyString& other) const{
	return MyStrCmp(m_pData, other.m_pData) == 0;
}
//toán tử so sánh khác
bool CMyString::operator!=(const CMyString& other) const {
	return MyStrCmp(m_pData, other.m_pData) != 0;
}
//toán tử bé hơn
bool CMyString::operator<(const CMyString& other) const {
	return MyStrCmp(m_pData, other.m_pData) < 0;
}
//toán tử lớn hơn
bool CMyString::operator>(const CMyString& other) const {
	return MyStrCmp(m_pData, other.m_pData) > 0;
}
//toán tử xuất
ostream& operator<<(ostream& os, const CMyString& str) {
	if (str.m_pData != nullptr) {
		os << str.m_pData;
	}
	return os;
}
//toán tử nhập
istream& operator>>(istream& is, CMyString& str) {
	char buffer[1024];
	if(is >> buffer) {
		delete[] str.m_pData;
		str.m_nLength = CMyString::MyStrLen(buffer);
		str.m_pData = new char[str.m_nLength + 1];
		CMyString::MyStrCpy(str.m_pData, buffer);
		str.m_pData[str.m_nLength] = '\0'; // Đảm bảo kết thúc chuỗi
	}
	return is;
}
//lấy kích thước của đối tượng
int CMyString::Length() const {
	return m_nLength;
}
//lấy đối tượng
const char* CMyString::CStr() const {
	return m_pData;
}
//kiểm tra rỗng
bool CMyString::IsEmpty() const {
	return m_nLength == 0;
}
//cắt chuỗi từ vị trí start với kích thước là count
CMyString CMyString::SubString(int start, int count) const {
	if (start < 0 || start >= m_nLength || count < 0) {
		throw std::out_of_range("CMyString::SubString: chi so bat dau hoac so luong khong hop le!");
	}
	if (start + count > m_nLength) {
		count = m_nLength - start; // Dieu chinh count neu vuot qua do dai chuoi
	}
	char* newData = new char[count + 1];
	for (int i = 0; i < count; ++i) {
		newData[i] = m_pData[start + i];
	}
	newData[count] = '\0'; // Kết thúc chuỗi
	CMyString result(newData);
	delete[] newData;
	return result;
}
//hàm chuyển chữ hoa thành chữ thường
CMyString CMyString::ToUpper() const {
	CMyString result(*this);
	for (int i = 0; i < m_nLength; ++i) {
		if (result.m_pData[i] >= 'a' && result.m_pData[i] <= 'z') {
			result.m_pData[i] -= ('a' - 'A');
		}
	}
	return result;
}
//hàm chuyẻn chữ thường thành chữ hoa
CMyString CMyString::ToLower() const {
	CMyString result(*this);
	for (int i = 0; i < m_nLength; ++i) {
		if (result.m_pData[i] >= 'A' && result.m_pData[i] <= 'Z') {
			result.m_pData[i] += ('a' - 'A');
		}
	}
	return result;
}
//hàm cắt các khoảng trắng ở đầu và cuối chuỗi 
CMyString CMyString::Trim()const {
	if (m_pData == nullptr || m_nLength == 0) {
		return CMyString("");
	}
	int left = 0;
	int right = m_nLength - 1;
	while (left < m_nLength &&(m_pData[left] == ' ' || m_pData[left] == '\t' ||m_pData[left] == '\n' || m_pData[left] == '\r')) {
		left++;
	}
	if (left == m_nLength) {
		return CMyString("");
	}
	while (right > left&&(m_pData[right] == ' ' || m_pData[right] == '\t'||m_pData[right] == '\n' || m_pData[right] == '\r')) {
		right--;
	}
	return SubString(left, right - left + 1);
}
//hàm tìm kiếm trả về vị trí xuất hiện đầu tien 
int CMyString::Find(const CMyString& sub, int startPos) const {
	if (startPos < 0) {
		startPos = 0;
	}
	if (sub.m_nLength == 0) {
		return (startPos <= m_nLength) ? startPos : -1;
	}
	if (sub.m_nLength > m_nLength || startPos > m_nLength - sub.m_nLength) {
		return -1;
	}
	for (int i = startPos; i <= m_nLength - sub.m_nLength; ++i) {
		bool match = true;
		for (int j = 0; j < sub.m_nLength; ++j) {
			if (m_pData[i + j] != sub.m_pData[j]) {
				match = false;
				break;
			}
		}
		if (match) {
			return i;
		}
	}
	return -1;
}
CMyArray<CMyString> CMyString::Split(char delimiter) const {
	CMyArray<CMyString> result;
	if (m_nLength == 0) {
		return result; // Chuỗi rỗng thì trả về mảng rỗng (size = 0)
	}

	int start = 0; // Vị trí bắt đầu của mảnh chuỗi hiện tại

	// Cho i chạy tới bằng m_nLength để xử lý luôn mảnh cuối cùng trước ký tự '\0'
	for (int i = 0; i <= m_nLength; ++i) {
		if (i == m_nLength || m_pData[i] == delimiter) {
			int subLen = i - start;
			char* subBuf = new char[subLen + 1];

			for (int j = 0; j < subLen; ++j) {
				subBuf[j] = m_pData[start + j];
			}
			subBuf[subLen] = '\0';

			result.PushBack(CMyString(subBuf));
			delete[] subBuf; // Giải phóng mảng tạm ngay sau khi đã nạp vào result

			start = i + 1; // Nhảy qua dấu phân cách để bắt đầu mảnh tiếp theo
		}
	}

	return result;
}
//hàm chuyển từ string sang int
int CMyString::ToInt() const {
	int i = 0;

	// Bỏ qua khoảng trắng đầu chuỗi
	while (i < m_nLength && (m_pData[i] == ' ' || m_pData[i] == '\t' ||
		m_pData[i] == '\n' || m_pData[i] == '\r')) {
		++i;
	}

	// Kiểm tra dấu '-' hoặc '+'
	int sign = 1;
	if (i < m_nLength && (m_pData[i] == '-' || m_pData[i] == '+')) {
		if (m_pData[i] == '-') {
			sign = -1;
		}
		++i;
	}

	// Duyệt các ký tự từ '0' đến '9' và ghép số
	int result = 0;
	while (i < m_nLength && m_pData[i] >= '0' && m_pData[i] <= '9') {
		int digit = m_pData[i] - '0';
		result = result * 10 + digit;
		++i;
	}

	//Nhân với dấu và trả về
	return sign * result;
}
//hàm chuyển từ string sang double
double CMyString::ToDouble() const {
	int i = 0;

	//	Bỏ qua khoảng trắng đầu chuỗi (giống ToInt)
	while (i < m_nLength && (m_pData[i] == ' ' || m_pData[i] == '\t' ||
		m_pData[i] == '\n' || m_pData[i] == '\r')) {
		++i;
	}

	//Xét dấu âm/dương (giống ToInt)
	double sign = 1.0;
	if (i < m_nLength && (m_pData[i] == '-' || m_pData[i] == '+')) {
		if (m_pData[i] == '-') {
			sign = -1.0;
		}
		++i;
	}

	//Đọc phần nguyên trước dấu chấm (giống ToInt)
	double intPart = 0.0;
	while (i < m_nLength && m_pData[i] >= '0' && m_pData[i] <= '9') {
		intPart = intPart * 10.0 + (m_pData[i] - '0');
		++i;
	}

	//Đọc phần thập phân nếu có dấu '.'
	double fracPart = 0.0;
	double divisor = 10.0;
	if (i < m_nLength && m_pData[i] == '.') {
		++i; // Bỏ qua ký tự '.'
		while (i < m_nLength && m_pData[i] >= '0' && m_pData[i] <= '9') {
			fracPart += (m_pData[i] - '0') / divisor;
			divisor *= 10.0;
			++i;
		}
	}

	return sign * (intPart + fracPart);
}
//hàm chuyển từ int sang string 
CMyString CMyString::FromInt(int value) {
	if (value == 0) {
		return CMyString("0");
	}

	long long num = value; // Dùng long long để tránh tràn số khi đổi dấu số âm nhỏ nhất
	bool isNegative = false;
	if (num < 0) {
		isNegative = true;
		num = -num;
	}

	// Bước 1: Tách từng chữ số từ phải sang trái (kết quả tạm sẽ bị ngược)
	char temp[32];
	int idx = 0;
	while (num > 0) {
		temp[idx++] = static_cast<char>('0' + (num % 10));
		num /= 10;
	}
	if (isNegative) {
		temp[idx++] = '-';
	}

	// Bước 2: Đảo ngược lại cho đúng thứ tự từ trái sang phải
	char buffer[32];
	for (int i = 0; i < idx; ++i) {
		buffer[i] = temp[idx - 1 - i];
	}
	buffer[idx] = '\0';

	return CMyString(buffer);
}
//hàm chuyển từ double sang string
CMyString CMyString::FromDouble(double value, int precision) {
	// Trường hợp không lấy số lẻ thập phân (ví dụ tiền VNĐ: 85000)
	if (precision <= 0) {
		long long rounded = (value >= 0.0)
			? static_cast<long long>(value + 0.5)
			: static_cast<long long>(value - 0.5);
		return FromInt(static_cast<int>(rounded));
	}

	CMyString result("");
	if (value < 0.0) {
		result += CMyString("-");
		value = -value;
	}

	// Nhân 10^precision để đưa phần thập phân lên thành số nguyên
	long long multiplier = 1;
	for (int i = 0; i < precision; ++i) {
		multiplier *= 10;
	}
	long long scaled = static_cast<long long>(value * multiplier + 0.5);

	long long intPart = scaled / multiplier;
	long long fracPart = scaled % multiplier;

	// Ghép phần nguyên + dấu chấm
	result += FromInt(static_cast<int>(intPart));
	result += CMyString(".");

	// Điền phần thập phân từ phải sang trái để giữ đủ các số 0 đứng sau dấu chấm (vd: .05)
	char fracBuf[32];
	for (int i = precision - 1; i >= 0; --i) {
		fracBuf[i] = static_cast<char>('0' + (fracPart % 10));
		fracPart /= 10;
	}
	fracBuf[precision] = '\0';
	result += CMyString(fracBuf);

	return result;
}

CMyString CMyString::ReadLine(istream& is) {
	int capacity = 64;
	int len = 0;
	char* buffer = new char[capacity];
	char ch;

	while (is.get(ch)) {
		if (ch == '\r') {
			continue; // Bỏ qua ký tự \r trên hệ điều hành Windows
		}
		if (ch == '\n') {
			break;    // Gặp Enter/xuống dòng thì dừng (và đã nuốt luôn ký tự \n khỏi bộ đệm)
		}

		// Tự động mở rộng vùng nhớ nếu dòng dài hơn sức chứa hiện tại
		if (len + 1 >= capacity) {
			capacity *= 2;
			char* newBuf = new char[capacity];
			for (int i = 0; i < len; ++i) {
				newBuf[i] = buffer[i];
			}
			delete[] buffer;
			buffer = newBuf;
		}
		buffer[len++] = ch;
	}

	buffer[len] = '\0';
	CMyString result(buffer);
	delete[] buffer;
	return result;
}