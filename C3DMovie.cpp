#include "C3DMovie.h"
C3DMovie::C3DMovie(){};
C3DMovie::C3DMovie(const CMyString& id, const CMyString& title, const CMyString& genre, int duration, double basePrice,
double glassesSurcharge, const CMyString& audioFormat) :CMovie(id, title, genre, duration, basePrice), m_GlassesSurcharge(glassesSurcharge), m_AudioFormat(audioFormat){}
C3DMovie::~C3DMovie() {}

double C3DMovie::GetGlassesSurcharge() const {
	return m_GlassesSurcharge;
}

CMyString C3DMovie::GetAudioFormat() const {
	return m_AudioFormat;
}

void C3DMovie::SetGlassesSurcharge(double surcharge) {
	if (surcharge < 0.0) {
		throw std::invalid_argument("C3DMovie: Phu thu kinh khong duoc am!");
	}
	m_GlassesSurcharge = surcharge;
}

void C3DMovie::SetAudioFormat(const CMyString& audioFomat) {
	if (audioFomat.Trim().Length() == 0) {
		throw std::invalid_argument("C3DMovie: Dinh dang am thanh khong duoc de trong!");
	}
	m_AudioFormat = audioFomat;
}

double C3DMovie::GetTicketBasePrice() const {
	return m_BasePrice + m_GlassesSurcharge;
}
CMyString C3DMovie::GetFormatType() const {
	return CMyString("3D");
}
void C3DMovie::PrintInfo() const {
	cout << "[Phim 3D] ";
	CMovie::PrintInfo();
	cout << " | Phu thu kinh 3D: " << m_GlassesSurcharge
		<< " | Am thanh: " << m_AudioFormat << endl;
}

CMyString C3DMovie::ToFileString() const {
	return CMovie::ToFileString() + "|" + CMyString::FromDouble(m_GlassesSurcharge) + "|" + m_AudioFormat;
}

void C3DMovie::FromFileString(const CMyString& line) {
	CMyArray<CMyString> parts = line.Split('|');
	if (parts.GetSize() < 7) {
		throw std::invalid_argument("C3DMovie: Du lieu dong file khong du 7 truong!");
	}
	CMovie::FromFileString(line);
	SetGlassesSurcharge(parts[5].Trim().ToDouble());
	SetAudioFormat(parts[6].Trim());
}