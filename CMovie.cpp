#include "CMovie.h"
CMovie::CMovie(){}
CMovie::CMovie(const CMyString& id, const CMyString& title, const CMyString& genre, int duration, double basePrice) {
	m_Id = id;
	m_Title = title;
	m_Duration = duration;
	m_BasePrice = basePrice;
	m_Genre = genre;
}
CMovie::~CMovie(){}


CMyString CMovie::GetId() const {
	return m_Id;
}
CMyString CMovie::GetTitle() const {
	return m_Title;
}
CMyString CMovie::GetGenre() const {
	return m_Genre;
}
int CMovie::GetDuration() const {
	return m_Duration;
}
double CMovie::GetBasePrice() const {
	return m_BasePrice;
}


void CMovie::SetId(const CMyString& id) {
    if (id.Trim().Length() == 0) {
        throw std::invalid_argument("CMovie: Ma phim khong duoc de trong!");
    }
    m_Id = id;
}

void CMovie::SetTitle(const CMyString& title) {
    if (title.Trim().Length() == 0) {
        throw std::invalid_argument("CMovie: Ten phim khong duoc de trong!");
    }
    m_Title = title;
}

void CMovie::SetGenre(const CMyString& genre) {
    if (genre.Trim().Length() == 0) {
        throw std::invalid_argument("CMovie: The loai phim khong duoc de trong!");
    }
    m_Genre = genre;
}

void CMovie::SetDuration(int duration) {
    if (duration <= 0) {
        throw std::invalid_argument("CMovie: Thoi luong phim phai lon hon 0 phut!");
    }
    m_Duration = duration;
}

void CMovie::SetBasePrice(double basePrice) {
    if (basePrice < 0.0) {
        throw std::invalid_argument("CMovie: Gia ve goc khong duoc am!");
    }
    m_BasePrice = basePrice;
}

double CMovie::GetTicketBasePrice() const {
    return m_BasePrice;
}

void CMovie::PrintInfo() const {
    cout << "Ma phim: " << m_Id
        << " | Ten: " << m_Title
        << " | The loai: " << m_Genre
        << " | Thoi luong: " << m_Duration << " phut"
        << " | Gia goc: " << m_BasePrice;
}

CMyString CMovie::ToFileString() const {
    // Dinh dang 5 cot: Id|Title|Genre|Duration|BasePrice
    return m_Id + "|" + m_Title + "|" + m_Genre + "|"
        + CMyString::FromInt(m_Duration) + "|" + CMyString::FromDouble(m_BasePrice);
}

void CMovie::FromFileString(const CMyString& line) {
    CMyArray<CMyString> parts = line.Split('|');
    if (parts.GetSize() < 5) {
        throw std::invalid_argument("CMovie: Du lieu dong file khong du 5 truong!");
    }
    SetId(parts[0].Trim());
    SetTitle(parts[1].Trim());
    SetGenre(parts[2].Trim());
    SetDuration(parts[3].Trim().ToInt());
    SetBasePrice(parts[4].Trim().ToDouble());
}