#pragma once   
#include <iostream>
template <typename T>
class CMyMatrix {
private:
    T** m_pData;    // Con tro cap 2 quen thuoc (mang cac dong)
    int m_nRows;    // So hang
    int m_nCols;    // So cot

    // Ham ho tro giai phong vung nho 2 chieu
    void FreeMemory() {
        if (m_pData != nullptr) {
            for (int i = 0; i < m_nRows; ++i) {
                delete[] m_pData[i]; // Xoa tung dong
            }
            delete[] m_pData;        // Xoa mang quan ly dong
            m_pData = nullptr;
        }
        m_nRows = 0;
        m_nCols = 0;
    }
public:
    // 1. Constructor mac dinh
    CMyMatrix() : m_pData(nullptr), m_nRows(0), m_nCols(0) {}

    // 2. Constructor khoi tao kich thuoc rows x cols
    CMyMatrix(int rows, int cols, const T& defaultValue = T())
        : m_pData(nullptr), m_nRows(0), m_nCols(0) {
        if (rows <= 0 || cols <= 0) {
            throw std::invalid_argument("CMyMatrix: So hang va so cot phai lon hon 0!");
        }
        m_nRows = rows;
        m_nCols = cols;
        m_pData = new T * [m_nRows];
        for (int i = 0; i < m_nRows; ++i) {
            m_pData[i] = new T[m_nCols];
            for (int j = 0; j < m_nCols; ++j) {
                m_pData[i][j] = defaultValue;
            }
        }
    }
    // 3. Copy Constructor (Rule of Three)
    CMyMatrix(const CMyMatrix<T>& other): m_pData(nullptr), m_nRows(other.m_nRows), m_nCols(other.m_nCols) {
        if (m_nRows > 0 && m_nCols > 0 && other.m_pData != nullptr) {
            m_pData = new T * [m_nRows];
            for (int i = 0; i < m_nRows; ++i) {
                m_pData[i] = new T[m_nCols];
                for (int j = 0; j < m_nCols; ++j) {
                    m_pData[i][j] = other.m_pData[i][j];
                }
            }
        }
    }
    // 4. Destructor (Rule of Three)
    ~CMyMatrix() {
        FreeMemory();
    }
    // 5. Copy Assignment Operator (Rule of Three)
    CMyMatrix<T>& operator=(const CMyMatrix<T>& other) {
        if (this == &other) {
            return *this;
        }

        // Cap phat vung nho moi truoc khi xoa vung nho cu
        T** newData = nullptr;
        if (other.m_nRows > 0 && other.m_nCols > 0 && other.m_pData != nullptr) {
            newData = new T * [other.m_nRows];
            for (int i = 0; i < other.m_nRows; ++i) {
                newData[i] = new T[other.m_nCols];
                for (int j = 0; j < other.m_nCols; ++j) {
                    newData[i][j] = other.m_pData[i][j];
                }
            }
        }
        FreeMemory();
        m_pData = newData;
        m_nRows = other.m_nRows;
        m_nCols = other.m_nCols;
        return *this;
    }
    // 6. Toan tu () truy xuat phan tu tai (row, col) co kiem tra bien
    T& operator()(int row, int col) {
        if (row < 0 || row >= m_nRows || col < 0 || col >= m_nCols) {
            throw std::out_of_range("CMyMatrix: Chi so hang hoac cot vuot ngoai pham vi!");
        }
        return m_pData[row][col]; // Truy xuat 2 chieu quen thuoc!
    }
    //lay gia tri co kiem tra bien khogn thay doi gia tri tai vi tri do duoc
    const T& operator()(int row, int col) const {
        if (row < 0 || row >= m_nRows || col < 0 || col >= m_nCols) {
            throw std::out_of_range("CMyMatrix: Chi so hang hoac cot vuot ngoai pham vi!");
        }
        return m_pData[row][col];
    }
    // Lấy giá trị tại (r, c) có kiểm tra biên
    const T& GetAt(int r, int c) const {
        if (r < 0 || r >= m_nRows || c < 0 || c >= m_nCols) {
            throw std::out_of_range("CMyMatrix: Chi so hang hoac cot vuot ngoai pham vi!");
        }
        return m_pData[r][c];
    }

    // Gán giá trị val tại (r, c) có kiểm tra biên
    void SetAt(int r, int c, const T& val) {
        if (r < 0 || r >= m_nRows || c < 0 || c >= m_nCols) {
            throw std::out_of_range("CMyMatrix: Chi so hang hoac cot vuot ngoai pham vi!");
        }
        m_pData[r][c] = val;
    }
    int GetRows() const { return m_nRows; }
    int GetCols() const { return m_nCols; }
    bool IsEmpty() const { return (m_nRows == 0 || m_nCols == 0); }

    // 7. Dien gia tri cho toan bo ma tran
    void Fill(const T& value) {
        for (int i = 0; i < m_nRows; ++i) {
            for (int j = 0; j < m_nCols; ++j) {
                m_pData[i][j] = value;
            }
        }
    }

    // 8. Thay doi kich thuoc ma tran
    void Resize(int newRows, int newCols, const T& defaultValue = T()) {
        if (newRows <= 0 || newCols <= 0) {
            throw std::invalid_argument("CMyMatrix: Kich thuoc moi phai lon hon 0!");
        }
        T** newData = new T * [newRows];
        for (int i = 0; i < newRows; ++i) {
            newData[i] = new T[newCols];
            for (int j = 0; j < newCols; ++j) {
                newData[i][j] = defaultValue;
            }
        }

        FreeMemory();
        m_pData = newData;
        m_nRows = newRows;
        m_nCols = newCols;
    }
};