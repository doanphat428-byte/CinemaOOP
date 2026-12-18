#pragma once
#include <iostream>
template <typename T>
class CMyArray
{
private:
    T* m_pItems;      // Con tro mang dong chua cac phan tu
    int m_nSize;      // So luong phan tu hien co trong mang
    int m_nCapacity;  // Suc chua toi da hien tai cua vung nho

    // Ham ho tro noi bo: mo rong suc chua khi mang day
    void ResizeCapacity(int newCapacity) {
        if (newCapacity <= m_nCapacity) {
            return;
        }
        T* newItems = new T[newCapacity];
        for (int i = 0; i < m_nSize; ++i) {
            newItems[i] = m_pItems[i];
        }
        delete[] m_pItems;
        m_pItems = newItems;
        m_nCapacity = newCapacity;
    }
public:
    // 1. Constructor mac dinh (khoi tao suc chua ban dau la 4)
    CMyArray() :m_pItems(nullptr), m_nSize(0), m_nCapacity(4) {
        m_pItems = new T[m_nCapacity];
    }
    // 2. Constructor co tham so suc chua
    //explicit dùng để không cho trình biên dịch tự dộng ép kiểu 
    explicit CMyArray(int capacity) :m_pItems(nullptr), m_nSize(0), m_nCapacity(capacity) {
        if (capacity < 0) {
            throw std::invalid_argument("CMyArray: Suc chua khoi tao khong duoc am!");
        }
        m_nCapacity = (capacity == 0) ? 4 : capacity;
        m_pItems = new T[m_nCapacity];
    }
    // 3. Copy Constructor: sao chep sau (Rule of Three)
    CMyArray(const CMyArray<T>& other) :m_pItems(nullptr), m_nSize(other.m_nSize), m_nCapacity(other.m_nCapacity) {
        int capphat = (m_nCapacity > 0) ? m_nCapacity : 4;
        m_pItems = new T[capphat];
        for (int i = 0; i < m_nSize; i++) {
            m_pItems[i] = other.m_pItems[i];
        }

    }
    // 4. Destructor: giai phong mang dong m_pItems (Rule of Three)
    ~CMyArray() {
        delete[]m_pItems;
        m_pItems = nullptr;
        m_nSize = 0;
        m_nCapacity = 0;
    }
    // 5. Copy Assignment Operator: kiem tra tu gan va sao chep sau (Rule of Three)
    CMyArray<T>& operator= (const CMyArray<T> &other){
        if (this == &other) {
            return *this;
        }
        int allocCap = (other.m_nCapacity > 0) ? other.m_nCapacity : 4;
        T* newItems = new T[allocCap];
        for (int i = 0; i < other.m_nSize; ++i) {
            newItems[i] = other.m_pItems[i];
        }

        delete[] m_pItems;
        m_pItems = newItems;
        m_nSize = other.m_nSize;
        m_nCapacity = allocCap;
        return *this;
    }
    // 6. Toan tu [] truy xuat phan tu kem kiem tra bien (ban ghi & ban doc)
    T& operator[](int index) {
        if (index < 0 || index >= m_nSize) {
            throw std::out_of_range("CMyArray: Chi so truy cap vuot ngoai pham vi mang!");
        }
        return m_pItems[index];
    }
    const T& operator[](int index) const {
        if (index < 0 || index >= m_nSize) {
            throw std::out_of_range("CMyArray: Chi so truy cap vuot ngoai pham vi mang!");
        }
        return m_pItems[index];
    }
    // 7. Them phan tu vao cuoi mang (tu dong nhan doi Capacity khi day)
    void PushBack(const T& item) {
        if (m_nSize >= m_nCapacity) {
            int capphat = (m_nCapacity == 0) ? 4 : m_nCapacity * 2;
            ResizeCapacity(capphat);          
        }
        m_pItems[m_nSize++] = item;
    }
    // 8. Chen phan tu vao vi tri index (day cac phan tu phia sau sang phai)
    void InsertAt(int index, const T& item) {
        if (index < 0 || index > m_nSize) {
            throw std::out_of_range("CMyArray: Vi tri chen khong hop le!");
        }
        if (m_nSize >= m_nCapacity) {
            int nextCap = (m_nCapacity == 0) ? 4 : m_nCapacity * 2;
            ResizeCapacity(nextCap);
        }
        for (int i = m_nSize; i > index; --i) {
            m_pItems[i] = m_pItems[i - 1];
        }
        m_pItems[index] = item;
        ++m_nSize;
    }
    // 9. Xoa phan tu tai vi tri index (don cac phan tu phia sau sang trai)
    void RemoveAt(int index) {
        if (index < 0 || index >= m_nSize) {
            throw std::out_of_range("CMyArray: Vi tri xoa khong hop le!");
        }
        for (int i = index; i < m_nSize - 1; ++i) {
            m_pItems[i] = m_pItems[i + 1];
        }
        m_pItems[m_nSize - 1] = T(); // Dat lai gia tri mac dinh cho o cuoi
        --m_nSize;
    }
    // 10. Xoa toan bo phan tu (giu lai Capacity da cap phat de tai su dung)
    void Clear() {
        for (int i = 0; i < m_nSize; ++i) {
            m_pItems[i] = T();
        }
        m_nSize = 0;
    }
    int GetSize() const {
        return m_nSize;
    }

    int GetCapacity() const {
        return m_nCapacity;
    }

    bool IsEmpty() const {
        return m_nSize == 0;
    }

    // 11. Sap xep mang (co the truyen ham so sanh tuy chinh hoac dung toan tu <)
    void Sort(bool (*cmp)(const T&, const T&) = nullptr) {
        if (m_nSize <= 1) {
            return;
        }
        for (int i = 0; i < m_nSize - 1; ++i) {
            int bestIdx = i;
            for (int j = i + 1; j < m_nSize; ++j) {
                bool isBetter = (cmp != nullptr)? cmp(m_pItems[j], m_pItems[bestIdx]): (m_pItems[j] < m_pItems[bestIdx]);
                if (isBetter) {
                    bestIdx = j;
                }
            }
            if (bestIdx != i) {
                T temp = m_pItems[i];
                m_pItems[i] = m_pItems[bestIdx];
                m_pItems[bestIdx] = temp;
            }
        }
    }
};

