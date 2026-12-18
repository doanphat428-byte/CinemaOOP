#include "CRoom.h"

CRoom::CRoom() {
	m_RoomId = "";
	m_RoomName = "";
}
CRoom::CRoom(const CMyString& roomId, const CMyString& roomName, int rows, int cols) {
	SetRoomId(roomId);
	SetRoomName(roomName);
    InitSeats(rows, cols);
}
CRoom::~CRoom() {}

CMyString CRoom::GetRoomId() const {
	return m_RoomId;
}
CMyString CRoom::GetRoomName() const {
	return m_RoomName;
}
int CRoom::GetCols() const {
	return m_SeatGrid.GetCols();
}
int CRoom::GetRows() const {
	return m_SeatGrid.GetRows();
}

void CRoom::SetRoomId(const CMyString& roomId) {
	if (roomId.Trim().Length() == 0) {
		throw std::invalid_argument("CRoom: Ma phong khong duoc la khoang trang!");
	}
	m_RoomId = roomId;
}
void CRoom::SetRoomName(const CMyString& roomName) {
	if (roomName.Trim().Length() == 0) {
		throw std::invalid_argument("CRoom: Ten phong khong the la khoang trang!");
	}
	m_RoomName = roomName;
}

void CRoom::InitSeats(int rows, int cols) {
    if (rows <= 0 || rows > 26 || cols <= 0) {
        throw std::invalid_argument("CRoom: So hang (1-26) hoac so cot ghe khong hop le!");
    }

    // 1. Cap phat ma tran 2 chieu kich thuoc rows x cols
    m_SeatGrid = CMyMatrix<CSeat>(rows, cols);

    // 2. Duyet tung o (r, c) de gan ma ghe va loai ghe
    for (int r = 0; r < rows; ++r) {
        char rowStr[2] = { static_cast<char>('A' + r), '\0' };
        CMyString rowPrefix(rowStr);

        for (int c = 0; c < cols; ++c) {
            CMyString seatCode = rowPrefix + CMyString::FromInt(c + 1);

            CMyString seatType = "Standard";
            if (rows > 1 && r == rows - 1) {
                seatType = "Couple"; // Hang cuoi cung la ghe doi
            }
            else if (r > 0) {
                seatType = "VIP";    // Cac hang giua la ghe VIP
            }

            m_SeatGrid(r, c) = CSeat(seatCode, seatType, false);
        }
    }
}

CSeat* CRoom::FindSeat(const CMyString& seatCode) {
    int r = m_SeatGrid.GetRows();
    int c = m_SeatGrid.GetCols();
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            if (m_SeatGrid(i, j).GetSeatCode() == seatCode) {
                return &m_SeatGrid(i, j);
            }
        }
    }
    return nullptr;
}

const CSeat* CRoom::FindSeat(const CMyString& seatCode) const {
    int r = m_SeatGrid.GetRows();
    int c = m_SeatGrid.GetCols();
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            if (m_SeatGrid(i, j).GetSeatCode() == seatCode) {
                return &m_SeatGrid(i, j);
            }
        }
    }
    return nullptr;
}

void  CRoom::BookSeat(const CMyString& seatCode) {
    if (FindSeat(seatCode) == nullptr) {
        throw std::invalid_argument("CRoom: Cho ngoi khon ton tai!");
    }
    CSeat* pseat = FindSeat(seatCode);
    pseat->Book();
}

void CRoom::CancelSeat(const CMyString& seatCode) {
    CSeat* pseat = FindSeat(seatCode);
    if (pseat == nullptr) {
        throw std::invalid_argument("CRoom: Cho ngoi khon ton tai!");
    }
    pseat->CancelBooking();
}

int CRoom::CountAvailableSeats() const {
    int cnt = 0;
    int r = m_SeatGrid.GetRows();
    int c = m_SeatGrid.GetCols();
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            if (!m_SeatGrid(i, j).IsBooked()) {
                cnt++;
            }
        }
    }
    return cnt;
}

void CRoom::PrintSeatMap() const {
    int rows = m_SeatGrid.GetRows();
    int cols = m_SeatGrid.GetCols();

    cout << "\n--- SO DO GHE PHONG " << m_RoomName << " (" << m_RoomId << ") ---\n";
    cout << "          [ MAN HINH ]\n\n";

    for (int i = 0; i < rows; ++i) {
        cout << static_cast<char>('A' + i) << "  ";
        for (int j = 0; j < cols; ++j) {
            m_SeatGrid(i, j).PrintSymbol();
            cout << " ";
        }
        cout << endl;
    }

    cout << "\nChu thich: [O] Thuong | [V] VIP/Couple | [X] Da dat\n";
}