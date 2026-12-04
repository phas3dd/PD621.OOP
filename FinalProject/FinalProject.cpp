#include <iostream>
#include <string>
using namespace std;

enum Genre{None_g, Action, Adventure, Comedy, Drama, Horror, Sceince_Fiction,
	Fantasy, Mystery, Romance, Animation, Documentary, Historical};
enum SeatType{None_s, Standart, VIP};

class Movie
{
	string title;
	Genre genre;
	int duration;
	int year;
	float rating;
	string description;
public:
	Movie() : title("None"), genre(None_g), duration(0), year(0), rating(0), description("None") {}
	Movie(string t, Genre g, int d, int y, float r, string de) :
		title(t), genre(g), duration(d), year(y), rating(r), description(de) {}
	void ShowInfo()
	{
		cout << "\t" << title << endl;;
		cout << "Title | " << title << endl;;
		cout << "Genre | "; switch (genre)
		{
		case None_g: cout << "None"; break;
		case Action: cout << "Action"; break;
		case Adventure: cout << "Adventure"; break;
		case Comedy: cout << "Comedy"; break;
		case Drama: cout << "Drama"; break;
		case Horror: cout << "Horror"; break;
		case Sceince_Fiction: cout << "Sceince Fiction"; break;
		case Fantasy: cout << "Fantasy"; break;
		case Mystery: cout << "Mystery"; break;
		case Romance: cout << "Romance"; break;
		case Animation: cout << "Animation"; break;
		case Documentary: cout << "Documentary"; break;
		case Historical: cout << "Historical"; break;
		} cout << endl;
		cout << "Duration | " << duration << endl;
		cout << "Year | " << year << endl;
		cout << "Rating | " << rating << endl;
		cout << "Description | " << description << endl;
	}
};
class Seat
{
	int row;
	int number;
	bool isAvailable;
	SeatType type;
public:
	Seat() : row(0), number(0), isAvailable(true), type(None_s) {}
	Seat(int r, int n, bool i, SeatType t) : row(r), number(n), isAvailable(i), type(t) {}
	void ShowInfo()
	{
		cout << "Row | " << row << endl;
		cout << "Number | " << number << endl;
		if (isAvailable == true)
		{
			cout << "Free" << endl;
		}
		else
		{
			cout << "Used" << endl;
		}


	}
	void Book() 
	{
		if (isAvailable) 
		{
			isAvailable = false;
			cout << "Seat booked successfully!" << endl;
		}
		else 
		{
			cout << "Seat is already used!" << endl;
		}
	}
	void Release()
	{
		isAvailable = true;
	}
	bool GetAvailability()
	{
		return isAvailable;
	}
	SeatType GetType()
	{
		return type;
	}
	int GetRow()
	{
		return row;
	}
	int GetNumber()
	{
		return number;
	}
};
class CinemaHall
{
	int hallNumber;
	int rows;
	int seatsInRow;
	Seat** seats;
	void Scheme()
	{
		seats = new Seat * [rows] {};
		try
		{
			for (int i = 0; i < rows; i++)
			{
				seats[i] = new Seat[seatsInRow];
				for (int j = 0; j < seatsInRow; j++)
				{
					if (i == 0)
					{
						seats[i][j] = Seat(i + 1, j + 1, true, VIP);
					}
					else
					{
						seats[i][j] = Seat(i + 1, j + 1, true, Standart);
					}
				}
			}
		}
		catch (...)
		{
			for (int i = 0; i < rows; i++)
			{
				delete[] seats[i];
			}
			delete[] seats;
			seats = nullptr;
			throw;
		}
	}

	void ClearSeats()
	{
		if (seats != nullptr)
		{
			for (int i = 0; i < rows; i++)
			{
				delete[] seats[i];
			}
			delete[] seats;
			seats = nullptr;
		}
	}
public:
	CinemaHall() : hallNumber(0), rows(0), seatsInRow(0), seats(nullptr) {}
	CinemaHall(int h, int r, int s) : hallNumber(h), rows(r), seatsInRow(s), seats(nullptr) 
	{
		if (h <= 0 or r <= 0 or s <= 0)
		{
			throw invalid_argument("Invalid cinema hall data");
		}
		Scheme();
	}
	~CinemaHall()
	{
		ClearSeats();
	}
	void ShowHall()
	{
		cout << "========== CINEMA HALL ==========" << endl;
		cout << "Hall number | " << hallNumber << endl;
		cout << "       SCREEN" << endl << endl;

		for (int i = 0; i < rows; i++)
		{
			for (int j = 0; j < seatsInRow; j++)
			{
				if (!seats[i][j].GetAvailability())
				{
					cout << "[X]";
				}
				else if (seats[i][j].GetType() == VIP)
				{
					cout << "[V]";
				}
				else
				{
					cout << "[O]";
				}
			}

			cout << endl;
		}

		cout << "\nO - Free, X - Occupied, V - VIP\n";
	}
	Seat* FindSeat(int r, int n)
	{
		if (r < 1 or r > rows or n < 1 or n > seatsInRow)
		{
			return nullptr;
		}
		return &seats[r - 1][n - 1];
	}
	int GetAvailableSeats()
	{
		int count;
		for (int i = 0; i < rows; i++)
		{
			for (int j = 0; j < seatsInRow; j++)
			{
				if (seats[i][j].GetAvailability())
				{
					count++;
				}
			}
		}
		return count;
	}
	void BookSeat(int r, int n)
	{
		Seat* seat = FindSeat(r, n);

		if (seat == nullptr)
		{
			cout << "Invalid seat!" << endl;
			return;
		}

		seat->Book();
	}
	void ReleaseSeat(int r, int n)
	{
		Seat* seat = FindSeat(r, n);

		if (seat == nullptr)
		{
			cout << "Invalid seat!" << endl;
			return;
		}

		seat->Release();
	}
	int GetHallNumber()
	{
		return hallNumber;
	}
};

int main()
{
	CinemaHall Cinema1(1, 8, 15);
}