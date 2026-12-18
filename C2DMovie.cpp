#include "C2DMovie.h"


C2DMovie::C2DMovie() {};
C2DMovie::C2DMovie(const CMyString& id, const CMyString& title, const CMyString& genre, int duration, double basePrice) :CMovie(id, title, genre, duration, basePrice) {};
C2DMovie::~C2DMovie() {};

CMyString C2DMovie::GetFormatType()const {
	return CMyString("2D");
}

void C2DMovie::PrintInfo() const {
	cout << "[Phim 2D] ";
	CMovie::PrintInfo();
	cout << endl;
}

CMyString C2DMovie::ToFileString() const {
	return CMovie::ToFileString();
}
void C2DMovie::FromFileString(const CMyString& line) {
	CMovie::FromFileString(line);
}