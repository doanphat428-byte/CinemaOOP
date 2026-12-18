#include "CCinemaManager.h"

CCinemaManager::CCinemaManager() {}
CCinemaManager::~CCinemaManager() {
	for (int i = 0; i < m_Tickets.GetSize(); ++i) {
		delete m_Tickets[i];
	}
	m_Tickets.Clear();

	for (int i = 0; i < m_Movies.GetSize(); ++i) {
		delete m_Movies[i];
	}
	m_Movies.Clear();

	for (int i = 0; i < m_People.GetSize(); ++i) {
		delete m_People[i];
	}
	m_People.Clear();
}

void CCinemaManager::AddPerson(CPerson* pPerson) {
	if (pPerson == nullptr) {
		throw std::invalid_argument("CCinemaManager: Con tro nhan su/khach hang rong!");
	}
	m_People.PushBack(pPerson);
}

void CCinemaManager::AddMovie(CMovie* pMovie) {
	if (pMovie == nullptr) {
		throw std::invalid_argument("CCinemaManager: Con tro phim rong!");
	}
	if (FindMovieById(pMovie->GetId()) != nullptr) {
		delete pMovie;
		throw std::invalid_argument("CCinemaManager: Ma phim da ton tai!");
	}
	m_Movies.PushBack(pMovie);
}

void CCinemaManager::AddRoom(const CRoom& room) {
	if (FindRoomById(room.GetRoomId()) != nullptr) {
		throw std::invalid_argument("CCinemaManager: Ma phong chieu da ton tai!");
	}
	m_Rooms.PushBack(room);
}

void CCinemaManager::AddShowtime(const CShowtime& showtime) {
	if (FindShowtimeById(showtime.GetShowtimeId()) != nullptr) {
		throw std::invalid_argument("CCinemaManager: Ma suat chieu da ton tai!");
	}
	m_Showtimes.PushBack(showtime);
}
CCustomer* CCinemaManager::FindCustomerByPhone(const CMyString& phone) const {
	int personSize = m_People.GetSize();
	for (int i = 0; i < personSize; ++i) {
		CCustomer* pCust = dynamic_cast<CCustomer*>(m_People[i]);
		if (pCust != nullptr && pCust->GetPhone() == phone) {
			return pCust;
		}
	}
	return nullptr;
}
CMovie* CCinemaManager::FindMovieById(const CMyString& movieId) const{
	int moviesize = m_Movies.GetSize();
	for (int i = 0; i < moviesize; i++) {
		if (m_Movies[i]->GetId() == movieId) {
			return m_Movies[i];
		}
	}
	return nullptr;
}

CRoom* CCinemaManager::FindRoomById(const CMyString& roomId) {
	int roomsize = m_Rooms.GetSize();
	for (int i = 0; i < roomsize; i++) {
		if (m_Rooms[i].GetRoomId() == roomId) {
			return &m_Rooms[i];
		}
	}
	return nullptr;
}


CShowtime* CCinemaManager::FindShowtimeById(const CMyString& showtimeId) {
	int showtimesize = m_Showtimes.GetSize();
	for (int i = 0; i < showtimesize; i++) {
		if (m_Showtimes[i].GetShowtimeId() == showtimeId) {
			return &m_Showtimes[i];
		}
	}
	return nullptr;
}

CTicket* CCinemaManager::BookTicket(const CMyString& ticketId, const CMyString& customerPhone,
	const CMyString& showtimeId, const CMyString& seatCode,
	const CMyString& ticketType, const CMyString& extraInfo) {
	CCustomer* pCust = FindCustomerByPhone(customerPhone);
	if (pCust == nullptr) {
		throw std::invalid_argument("CCinemaManager: Khong tim thay khach hang co SDT nay!");
	}

	CShowtime* pShowtime = FindShowtimeById(showtimeId);
	if (pShowtime == nullptr) {
		throw std::invalid_argument("CCinemaManager: Khong tim thay ma suat chieu!");
	}

	// 1. Giu ghe truc tiep tren ban sao phong cua suat chieu nay
	pShowtime->BookSeat(seatCode);

	// 2. Tao dung loai ve da hinh; neu loi thi tra lai ghe (rollback)
	CTicket* pNewTicket = nullptr;
	try {
		if (ticketType == "Standard") {
			pNewTicket = new CStandardTicket(ticketId, pCust, pShowtime, seatCode);
		}
		else if (ticketType == "VIP") {
			pNewTicket = new CVIPTicket(ticketId, pCust, pShowtime, seatCode);
		}
		else if (ticketType == "Student") {
			pNewTicket = new CStudentTicket(ticketId, pCust, pShowtime, seatCode, extraInfo);
		}
		else {
			throw std::invalid_argument("CCinemaManager: Loai ve khong hop le!");
		}
	}
	catch (...) {
		pShowtime->CancelSeat(seatCode);
		throw;
	}

	// 3. Luu ve va cong diem tich luy (10.000 VND = 1 diem)
	m_Tickets.PushBack(pNewTicket);
	int earnedPoints = static_cast<int>(pNewTicket->CalculatePrice() / 10000.0);
	pCust->AddPoints(earnedPoints);

	return pNewTicket;
}

void CCinemaManager::CancelTicket(const CMyString& ticketId) {
	int ticketSize = m_Tickets.GetSize();
	for (int i = 0; i < ticketSize; ++i) {
		if (m_Tickets[i]->GetTicketId() == ticketId) {
			CTicket* pTicket = m_Tickets[i];

			// 1. Tra lai ghe trong cho suat chieu TRUOC khi huy doi tuong ve
			if (pTicket->GetShowtime() != nullptr) {
				pTicket->GetShowtime()->CancelSeat(pTicket->GetSeatCode());
			}

			// 2. Giai phong vung nho Heap cua ve roi xoa o con tro khoi mang
			delete pTicket;
			m_Tickets.RemoveAt(i);
			return;
		}
	}

	throw std::invalid_argument("CCinemaManager: Khong tim thay ma ve can huy!");
}

void CCinemaManager::PrintAllMovies() const {
	cout << "\n========== DANH SACH PHIM ==========\n";
	int n = m_Movies.GetSize();
	if (n == 0) {
		cout << "(Chua co phim nao)\n";
		return;
	}
	for (int i = 0; i < n; ++i) {
		m_Movies[i]->PrintInfo();
	}
}

void CCinemaManager::PrintAllTickets() const {
	cout << "\n========== DANH SACH VE DA BAN ==========\n";
	int n = m_Tickets.GetSize();
	if (n == 0) {
		cout << "(Chua co ve nao duoc ban)\n";
		return;
	}
	for (int i = 0; i < n; ++i) {
		m_Tickets[i]->PrintInfo();
	}
}
void CCinemaManager::PrintAllShowtimes() const {
	cout << "\n========== LICH SUAT CHIEU ==========\n";
	int n = m_Showtimes.GetSize();
	if (n == 0) {
		cout << "(Chua co suat chieu nao)\n";
		return;
	}
	for (int i = 0; i < n; ++i) {
		m_Showtimes[i].PrintInfo();
	}
}
void CCinemaManager::PrintAllCustomers() const {
	cout << "\n========== DANH SACH KHACH HANG ==========\n";
	int count = 0;
	int n = m_People.GetSize();
	for (int i = 0; i < n; ++i) {
		CCustomer* pCust = dynamic_cast<CCustomer*>(m_People[i]);
		if (pCust != nullptr) {
			pCust->PrintInfo();
			count++;
		}
	}
	if (count == 0) {
		cout << "(Chua co khach hang nao)\n";
	}
}
void CCinemaManager::SortMoviesByTitle() {
	int n = m_Movies.GetSize();
	for (int i = 0; i < n - 1; ++i) {
		for (int j = i + 1; j < n; ++j) {
			if (m_Movies[j]->GetTitle() < m_Movies[i]->GetTitle()) {
				CMovie* temp = m_Movies[i];
				m_Movies[i] = m_Movies[j];
				m_Movies[j] = temp;
			}
		}
	}
}
double CCinemaManager::CalculateTotalRevenue() const {
	double total = 0.0;
	int n = m_Tickets.GetSize();
	for (int i = 0; i < n; ++i) {
		total += m_Tickets[i]->CalculatePrice();
	}
	return total;
}

void CCinemaManager::SaveTicketsToFile(const CMyString& fileName) const {
	ofstream outFile(fileName.CStr());
	if (!outFile.is_open()) {
		throw std::runtime_error("CCinemaManager: Khong the mo file de ghi danh sach ve!");
	}

	int n = m_Tickets.GetSize();
	for (int i = 0; i < n; ++i) {
		outFile << m_Tickets[i]->ToFileString().CStr() << "\n";
	}
	outFile.close();
}

void CCinemaManager::SaveMoviesToFile(const CMyString& fileName) const {
	ofstream outFile(fileName.CStr());
	if (!outFile.is_open()) {
		throw std::runtime_error("CCinemaManager: Khong the mo file de ghi danh sach phim!");
	}

	int n = m_Movies.GetSize();
	for (int i = 0; i < n; ++i) {
		outFile << m_Movies[i]->ToFileString().CStr() << "\n";
	}
	outFile.close();
}