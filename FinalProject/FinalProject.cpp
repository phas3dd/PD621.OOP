#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <cstdlib>
#ifdef _WIN32
#include <windows.h>
#endif
#include <iomanip>
using namespace std;

enum Genre
{
    Action,
    Adventure,
    Comedy,
    Drama,
    Horror,
    Science_Fiction,
    Fantasy,
    Mystery,
    Romance,
    Animation,
    Documentary,
    Historical
};

enum SeatType
{
    Standard,
    VIP
};

void ClearConsole()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void PauseConsole()
{
#ifdef _WIN32
    system("pause");
#endif
}

vector<string> SplitLine(string line)
{
    vector<string> parts;
    string part;
    stringstream stream(line);
    while (getline(stream, part, '|'))
    {
        parts.push_back(part);
    }
    return parts;
}

string GenreToString(Genre genre)
{
    switch (genre)
    {
    case Action: return "Action";
    case Adventure: return "Adventure";
    case Comedy: return "Comedy";
    case Drama: return "Drama";
    case Horror: return "Horror";
    case Science_Fiction: return "Science Fiction";
    case Fantasy: return "Fantasy";
    case Mystery: return "Mystery";
    case Romance: return "Romance";
    case Animation: return "Animation";
    case Documentary: return "Documentary";
    case Historical: return "Historical";
    default: return "Unknown";
    }
}
Genre ChooseGenre()
{
    cout << "\nChoose genre:\n";
    cout << "1. Action\n";
    cout << "2. Adventure\n";
    cout << "3. Comedy\n";
    cout << "4. Drama\n";
    cout << "5. Horror\n";
    cout << "6. Science Fiction\n";
    cout << "7. Fantasy\n";
    cout << "8. Mystery\n";
    cout << "9. Romance\n";
    cout << "10. Animation\n";
    cout << "11. Documentary\n";
    cout << "12. Historical\n";
    int choice;
    cout << "Your choice: ";
    cin >> choice;
    if (choice < 1 or choice > 12)
    {
        cout << "Invalid genre. Action was selected.\n";
        choice = 1;
    }
    return static_cast<Genre>(choice);
}

int TimeToMinutes(string time)
{
    if (time.length() != 5 or time[2] != ':')
    {
        return -1;
    }
    if (time[0] < '0' or time[0] > '9' or
        time[1] < '0' or time[1] > '9' or
        time[3] < '0' or time[3] > '9' or
        time[4] < '0' or time[4] > '9')
    {
        return -1;
    }

    int hours = (time[0] - '0') * 10 + time[1] - '0';
    int minutes = (time[3] - '0') * 10 + time[4] - '0';
    if (hours > 23 or minutes > 59)
    {
        return -1;
    }
    return hours * 60 + minutes;
}
bool IsValidDate(string date)
{
    if (date.length() != 10)
    {
        return false;
    }
    if (date[2] != '.' or date[5] != '.')
    {
        return false;
    }
    for (int i = 0; i < 10; i++)
    {
        if (i == 2 or i == 5)
        {
            continue;
        }
        if (date[i] < '0' or date[i] > '9')
        {
            return false;
        }
    }

    int day = stoi(date.substr(0, 2));
    int month = stoi(date.substr(3, 2));
    if (day < 1 or day > 31 or month < 1 or month > 12)
    {
        return false;
    }
    return true;
}

class Movie
{
private:
    int id;
    string title;
    Genre genre;
    int duration;
    int year;
    double rating;
    string description;
public:
    Movie(int movieId, string movieTitle, Genre movieGenre, int movieDuration,
        int movieYear, double movieRating, string movieDescription)
        : id(movieId), title(movieTitle), genre(movieGenre), duration(movieDuration),
        year(movieYear), rating(movieRating), description(movieDescription)
    {
    }
    int GetId() const { return id; }
    string GetTitle() const { return title; }
    Genre GetGenre() const { return genre; }
    int GetDuration() const { return duration; }
    int GetYear() const { return year; }
    double GetRating() const { return rating; }
    string GetDescription() const { return description; }
    void Edit()
    {
        cin.ignore();
        cout << "New title: ";
        getline(cin, title);
        genre = ChooseGenre();

        cout << "Duration in minutes: ";
        cin >> duration;
        cout << "Release year: ";
        cin >> year;
        cout << "Rating from 0 to 10: ";
        cin >> rating;
        cin.ignore();
        cout << "Description: ";
        getline(cin, description);
    }
    void ShowInfo() const
    {
        cout << "ID: " << id << endl;
        cout << "Title: " << title << endl;
        cout << "Genre: " << GenreToString(genre) << endl;
        cout << "Duration: " << duration << " minutes" << endl;
        cout << "Year: " << year << endl;
        cout << "Rating: " << rating << "/10" << endl;
        cout << "Description: " << description << endl;
    }
};

class Seat
{
private:
    int row;
    int number;
    SeatType type;
public:
    Seat(int seatRow, int seatNumber, SeatType seatType)
        : row(seatRow), number(seatNumber), type(seatType)
    {
    }
    int GetRow() const { return row; }
    int GetNumber() const { return number; }
    SeatType GetType() const { return type; }
};

class CinemaHall
{
private:
    int id;
    int rows;
    int seatsInRow;
    vector<Seat> seats;
public:
    CinemaHall(int hallId, int hallRows, int hallSeats)
        : id(hallId), rows(hallRows), seatsInRow(hallSeats)
    {
        for (int i = 1; i <= rows; i++)
        {
            for (int j = 1; j <= seatsInRow; j++)
            {
                SeatType type = Standard;
                if (i > rows - 2)
                {
                    type = VIP;
                }
                seats.push_back(Seat(i, j, type));
            }
        }
    }
    int GetId() const { return id; }
    int GetRows() const { return rows; }
    int GetSeatsInRow() const { return seatsInRow; }
    int GetCapacity() const { return static_cast<int>(seats.size()); }
    Seat* FindSeat(int row, int number)
    {
        for (int i = 0; i < static_cast<int>(seats.size()); i++)
        {
            if (seats[i].GetRow() == row and seats[i].GetNumber() == number)
            {
                return &seats[i];
            }
        }
        return nullptr;
    }
};

class Screening
{
private:
    int id;
    int movieId;
    int hallId;
    string date;
    string time;
    double basePrice;
    bool cancelled;
public:
    Screening(int screeningId, int filmId, int cinemaHallId, string screeningDate,
        string screeningTime, double price, bool isCancelled = false)
        : id(screeningId), movieId(filmId), hallId(cinemaHallId), date(screeningDate),
        time(screeningTime), basePrice(price), cancelled(isCancelled)
    {
    }
    int GetId() const { return id; }
    int GetMovieId() const { return movieId; }
    int GetHallId() const { return hallId; }
    string GetDate() const { return date; }
    string GetTime() const { return time; }
    double GetBasePrice() const { return basePrice; }
    bool IsCancelled() const { return cancelled; }
    void Cancel() { cancelled = true; }
};

class Customer
{
private:
    int id;
    string name;
    string phone;
public:
    Customer(int customerId, string customerName, string customerPhone)
        : id(customerId), name(customerName), phone(customerPhone)
    {
    }
    int GetId() const { return id; }
    string GetName() const { return name; }
    string GetPhone() const { return phone; }
    void ShowInfo() const
    {
        cout << "ID: " << id << " | Name: " << name << " | Phone: " << phone << endl;
    }
};

class Ticket
{
private:
    int id;
    int screeningId;
    int customerId;
    int row;
    int seatNumber;
    double price;
    bool active;
public:
    Ticket(int ticketId, int showId, int clientId, int seatRow, int number,
        double ticketPrice, bool isActive = true)
        : id(ticketId), screeningId(showId), customerId(clientId), row(seatRow),
        seatNumber(number), price(ticketPrice), active(isActive)
    {
    }
    int GetId() const { return id; }
    int GetScreeningId() const { return screeningId; }
    int GetCustomerId() const { return customerId; }
    int GetRow() const { return row; }
    int GetSeatNumber() const { return seatNumber; }
    double GetPrice() const { return price; }
    bool IsActive() const { return active; }
    void Refund() { active = false; }
};

class Cinema
{
private:
    vector<Movie> movies;
    vector<CinemaHall> halls;
    vector<Screening> screenings;
    vector<Customer> customers;
    vector<Ticket> tickets;
    int NextMovieId() const
    {
        int id = 1;
        for (int i = 0; i < static_cast<int>(movies.size()); i++)
        {
            if (movies[i].GetId() >= id)
            {
                id = movies[i].GetId() + 1;
            }
        }
        return id;
    }
    int NextHallId() const
    {
        int id = 1;
        for (int i = 0; i < static_cast<int>(halls.size()); i++)
        {
            if (halls[i].GetId() >= id)
            {
                id = halls[i].GetId() + 1;
            }
        }
        return id;
    }
    int NextScreeningId() const
    {
        int id = 1;
        for (int i = 0; i < static_cast<int>(screenings.size()); i++)
        {
            if (screenings[i].GetId() >= id)
            {
                id = screenings[i].GetId() + 1;
            }
        }
        return id;
    }
    int NextCustomerId() const
    {
        int id = 1;
        for (int i = 0; i < static_cast<int>(customers.size()); i++)
        {
            if (customers[i].GetId() >= id)
            {
                id = customers[i].GetId() + 1;
            }
        }
        return id;
    }
    int NextTicketId() const
    {
        int id = 1;
        for (int i = 0; i < static_cast<int>(tickets.size()); i++)
        {
            if (tickets[i].GetId() >= id)
            {
                id = tickets[i].GetId() + 1;
            }
        }
        return id;
    }
    Movie* FindMovie(int id)
    {
        for (int i = 0; i < static_cast<int>(movies.size()); i++)
        {
            if (movies[i].GetId() == id)
            {
                return &movies[i];
            }
        }
        return nullptr;
    }
    CinemaHall* FindHall(int id)
    {
        for (int i = 0; i < static_cast<int>(halls.size()); i++)
        {
            if (halls[i].GetId() == id)
            {
                return &halls[i];
            }
        }
        return nullptr;
    }
    Screening* FindScreening(int id)
    {
        for (int i = 0; i < static_cast<int>(screenings.size()); i++)
        {
            if (screenings[i].GetId() == id)
            {
                return &screenings[i];
            }
        }
        return nullptr;
    }
    Customer* FindCustomer(int id)
    {
        for (int i = 0; i < static_cast<int>(customers.size()); i++)
        {
            if (customers[i].GetId() == id)
            {
                return &customers[i];
            }
        }
        return nullptr;
    }
    Ticket* FindTicket(int id)
    {
        for (int i = 0; i < static_cast<int>(tickets.size()); i++)
        {
            if (tickets[i].GetId() == id)
            {
                return &tickets[i];
            }
        }
        return nullptr;
    }
    bool IsSeatOccupied(int screeningId, int row, int number) const
    {
        for (int i = 0; i < static_cast<int>(tickets.size()); i++)
        {
            if (tickets[i].GetScreeningId() == screeningId and
                tickets[i].GetRow() == row and
                tickets[i].GetSeatNumber() == number and
                tickets[i].IsActive())
            {
                return true;
            }
        }
        return false;
    }
    bool HasActiveTicketsForScreening(int screeningId) const
    {
        for (int i = 0; i < static_cast<int>(tickets.size()); i++)
        {
            if (tickets[i].GetScreeningId() == screeningId and tickets[i].IsActive())
            {
                return true;
            }
        }
        return false;
    }
    void ShowMovieList() const
    {
        if (movies.empty())
        {
            cout << "There are no movies.\n";
            return;
        }
        for (int i = 0; i < static_cast<int>(movies.size()); i++)
        {
            cout << "\n-------------------------\n";
            movies[i].ShowInfo();
        }
    }
    void ShowHallList() const
    {
        if (halls.empty())
        {
            cout << "There are no cinema halls.\n";
            return;
        }
        for (int i = 0; i < static_cast<int>(halls.size()); i++)
        {
            cout << "Hall ID: " << halls[i].GetId()
                << " | Rows: " << halls[i].GetRows()
                << " | Seats in row: " << halls[i].GetSeatsInRow()
                << " | Capacity: " << halls[i].GetCapacity() << endl;
        }
    }
    void ShowScreeningList() const
    {
        if (screenings.empty())
        {
            cout << "There are no screenings.\n";
            return;
        }
        for (int i = 0; i < static_cast<int>(screenings.size()); i++)
        {
            const Screening& screening = screenings[i];
            const Movie* movie = nullptr;
            for (int j = 0; j < static_cast<int>(movies.size()); j++)
            {
                if (movies[j].GetId() == screening.GetMovieId())
                {
                    movie = &movies[j];
                    break;
                }
            }
            cout << "\nScreening ID: " << screening.GetId() << endl;
            cout << "Movie: ";
            if (movie != nullptr)
            {
                cout << movie->GetTitle();
            }
            else
            {
                cout << "Unknown movie";
            }
            cout << endl;
            cout << "Hall: " << screening.GetHallId() << endl;
            cout << "Date: " << screening.GetDate() << endl;
            cout << "Time: " << screening.GetTime() << endl;
            cout << "Base price: " << screening.GetBasePrice() << " UAH" << endl;
            if (screening.IsCancelled())
            {
                cout << "Status: CANCELLED\n";
            }
            else
            {
                cout << "Status: Active\n";
            }
        }
    }
    void ShowCustomers() const
    {
        if (customers.empty())
        {
            cout << "There are no customers.\n";
            return;
        }
        for (int i = 0; i < static_cast<int>(customers.size()); i++)
        {
            customers[i].ShowInfo();
        }
    }

    int RegisterCustomer()
    {
        cout << "\nCUSTOMER REGISTRATION\n";
        string name;
        string phone;
        cin.ignore();
        cout << "Customer name: ";
        getline(cin, name);
        cout << "Phone number: ";
        getline(cin, phone);
        if (name.empty() or phone.empty())
        {
            cout << "Name and phone are required.\n";
            return 0;
        }
        int id = NextCustomerId();
        customers.push_back(Customer(id, name, phone));
        cout << "Customer registered. Customer ID: " << id << endl;
        return id;
    }
    bool HasScheduleConflict(int hallId, string date, string time, int duration) const
    {
        int newStart = TimeToMinutes(time);
        int newEnd = newStart + duration + 15;
        for (int i = 0; i < static_cast<int>(screenings.size()); i++)
        {
            const Screening& oldScreening = screenings[i];
            if (oldScreening.GetHallId() != hallId or
                oldScreening.GetDate() != date or oldScreening.IsCancelled())
            {
                continue;
            }
            int oldStart = TimeToMinutes(oldScreening.GetTime());
            int oldDuration = 0;
            for (int j = 0; j < static_cast<int>(movies.size()); j++)
            {
                if (movies[j].GetId() == oldScreening.GetMovieId())
                {
                    oldDuration = movies[j].GetDuration();
                    break;
                }
            }

            int oldEnd = oldStart + oldDuration + 15;
            if (newStart < oldEnd and oldStart < newEnd)
            {
                return true;
            }
        }
        return false;
    }
    void AddMovie()
    {
        cout << "\nADD MOVIE\n";
        string title;
        string description;
        cin.ignore();
        cout << "Title: ";
        getline(cin, title);
        Genre genre = ChooseGenre();

        int duration;
        cout << "Duration in minutes: ";
        cin >> duration;
        int year;
        cout << "Release year: ";
        cin >> year;
        double rating;
        cout << "Rating from 0 to 10: ";
        cin >> rating;

        cin.ignore();
        cout << "Description: ";
        getline(cin, description);
        if (title.empty() or duration <= 0 or year < 1888 or rating < 0 or rating > 10)
        {
            cout << "Movie data is invalid.\n";
            return;
        }
        int id = NextMovieId();
        movies.push_back(Movie(id, title, genre, duration, year, rating, description));
        cout << "Movie added. Movie ID: " << id << endl;
    }
    void EditMovie()
    {
        ShowMovieList();
        int id;
        cout << "Enter movie ID to edit: ";
        cin >> id;
        Movie* movie = FindMovie(id);
        if (movie == nullptr)
        {
            cout << "Movie not found.\n";
            return;
        }
        movie->Edit();
        cout << "Movie information updated.\n";
    }
    void DeleteMovie()
    {
        ShowMovieList();
        int id;
        cout << "Enter movie ID to delete: ";
        cin >> id;
        for (int i = 0; i < static_cast<int>(screenings.size()); i++)
        {
            if (screenings[i].GetMovieId() == id)
            {
                cout << "Cannot delete a movie that has screenings.\n";
                return;
            }
        }
        for (int i = 0; i < static_cast<int>(movies.size()); i++)
        {
            if (movies[i].GetId() == id)
            {
                movies.erase(movies.begin() + i);
                cout << "Movie deleted.\n";
                return;
            }
        }
        cout << "Movie not found.\n";
    }
    void ManageMovies()
    {
        int choice;
        do
        {
            ClearConsole();
            ShowMenuHeader("MOVIE MANAGEMENT");
            ShowMenuOption("[1] Show all movies");
            ShowMenuOption("[2] Add movie");
            ShowMenuOption("[3] Edit movie");
            ShowMenuOption("[4] Delete movie");
            ShowMenuOption("[0] Back");
            cout << "  +==========================================================================================================+\n";
            cout << "\n\n                                      ENTER YOUR CHOICE: ";
            cin >> choice;

            if (choice == 1)
            {
                ShowMovieList();
            }
            else if (choice == 2)
            {
                AddMovie();
            }
            else if (choice == 3)
            {
                EditMovie();
            }
            else if (choice == 4)
            {
                DeleteMovie();
            }
            else if (choice != 0)
            {
                cout << "Invalid menu item.\n";
            }

            if (choice != 0)
            {
                PauseConsole();
            }
        } while (choice != 0);
    }
    void AddHall()
    {
        cout << "\nADD CINEMA HALL\n";
        int rows;
        cout << "Number of rows: ";
        cin >> rows;
        int seats;
        cout << "Seats in each row: ";
        cin >> seats;
        if (rows <= 0 or seats <= 0 or rows > 30 or seats > 30)
        {
            cout << "Invalid hall size. Maximum is 30 by 30.\n";
            return;
        }
        int id = NextHallId();
        halls.push_back(CinemaHall(id, rows, seats));
        cout << "Hall created. Hall ID: " << id << endl;
        cout << "The last two rows contain VIP seats.\n";
    }

    void ManageHalls()
    {
        int choice;
        do
        {
            ClearConsole();
            ShowMenuHeader("CINEMA HALL MANAGEMENT");
            ShowMenuOption("[1] Show all cinema halls");
            ShowMenuOption("[2] Add cinema hall");
            ShowMenuOption("[0] Back");
            cout << "  +==========================================================================================================+\n";
            cout << "\n\n                                      ENTER YOUR CHOICE: ";
            cin >> choice;

            if (choice == 1)
            {
                ShowHallList();
            }
            else if (choice == 2)
            {
                AddHall();
            }
            else if (choice != 0)
            {
                cout << "Invalid menu item.\n";
            }

            if (choice != 0)
            {
                PauseConsole();
            }
        } while (choice != 0);
    }

    void AddScreening()
    {
        if (movies.empty() or halls.empty())
        {
            cout << "Add at least one movie and one hall first.\n";
            return;
        }
        cout << "\nAVAILABLE MOVIES\n";
        ShowMovieList();
        int movieId;
        cout << "Movie ID: ";
        cin >> movieId;
        Movie* movie = FindMovie(movieId);
        if (movie == nullptr)
        {
            cout << "Movie not found.\n";
            return;
        }
        cout << "\nAVAILABLE HALLS\n";
        ShowHallList();
        int hallId;
        cout << "Hall ID: ";
        cin >> hallId;
        if (FindHall(hallId) == nullptr)
        {
            cout << "Hall not found.\n";
            return;
        }
        string date;
        cin.ignore();
        cout << "Date (DD.MM.YYYY): ";
        getline(cin, date);
        if (!IsValidDate(date))
        {
            cout << "Invalid date format. Use DD.MM.YYYY.\n";
            return;
        }

        string time;
        cout << "Time (HH:MM): ";
        getline(cin, time);
        if (TimeToMinutes(time) < 0)
        {
            cout << "Invalid time. Use HH:MM.\n";
            return;
        }
        double price;
        cout << "Base ticket price: ";
        cin >> price;
        if (price <= 0)
        {
            cout << "Price must be greater than zero.\n";
            return;
        }
        if (HasScheduleConflict(hallId, date, time, movie->GetDuration()))
        {
            cout << "Schedule conflict. There must be at least 15 minutes between screenings.\n";
            return;
        }

        int id = NextScreeningId();
        screenings.push_back(Screening(id, movieId, hallId, date, time, price));
        cout << "Screening created. Screening ID: " << id << endl;
    }

    void CancelScreening()
    {
        ShowScreeningList();
        int id;
        cout << "Screening ID to cancel: ";
        cin >> id;
        Screening* screening = FindScreening(id);
        if (screening == nullptr)
        {
            cout << "Screening not found.\n";
            return;
        }
        if (screening->IsCancelled())
        {
            cout << "This screening is already cancelled.\n";
            return;
        }
        if (HasActiveTicketsForScreening(id))
        {
            cout << "There are active tickets. Refund them before cancelling the screening.\n";
            return;
        }
        screening->Cancel();
        cout << "Screening cancelled.\n";
    }

    void ManageScreenings()
    {
        int choice;
        do
        {
            ClearConsole();
            ShowMenuHeader("SCREENING MANAGEMENT");
            ShowMenuOption("[1] Show all screenings");
            ShowMenuOption("[2] Add screening");
            ShowMenuOption("[3] Cancel screening");
            ShowMenuOption("[0] Back");
            cout << "  +==========================================================================================================+\n";
            cout << "\n\n                                      ENTER YOUR CHOICE: ";
            cin >> choice;

            if (choice == 1)
            {
                ShowScreeningList();
            }
            else if (choice == 2)
            {
                AddScreening();
            }
            else if (choice == 3)
            {
                CancelScreening();
            }
            else if (choice != 0)
            {
                cout << "Invalid menu item.\n";
            }

            if (choice != 0)
            {
                PauseConsole();
            }
        } while (choice != 0);
    }

    void ShowSeatMap(const Screening& screening)
    {
        CinemaHall* hall = FindHall(screening.GetHallId());
        if (hall == nullptr)
        {
            cout << "Cinema hall not found.\n";
            return;
        }
        cout << "\n============== SCREEN ==============\n\n";
        for (int row = 1; row <= hall->GetRows(); row++)
        {
            for (int number = 1; number <= hall->GetSeatsInRow(); number++)
            {
                Seat* seat = hall->FindSeat(row, number);
                if (IsSeatOccupied(screening.GetId(), row, number))
                {
                    cout << "[X]";
                }
                else if (seat != nullptr and seat->GetType() == VIP)
                {
                    cout << "[V]";
                }
                else
                {
                    cout << "[O]";
                }
            }
            cout << "  Row " << row << endl;
        }
        cout << "\n[O] Standard free  [V] VIP free  [X] Occupied\n";
    }

    void BuyTickets()
    {
        ShowScreeningList();
        int screeningId;
        cout << "Choose screening ID: ";
        cin >> screeningId;
        Screening* screening = FindScreening(screeningId);
        if (screening == nullptr or screening->IsCancelled())
        {
            cout << "Screening not found or cancelled.\n";
            return;
        }

        int customerId = 0;
        if (customers.empty())
        {
            cout << "There are no registered customers. Please register first.\n";
            customerId = RegisterCustomer();
        }
        else
        {
            cout << "\nCUSTOMERS\n";
            ShowCustomers();
            cout << "0. Register a new customer\n";
            cout << "Customer ID: ";
            cin >> customerId;
            if (customerId == 0)
            {
                customerId = RegisterCustomer();
            }
            else if (FindCustomer(customerId) == nullptr)
            {
                cout << "Customer not found.\n";
                return;
            }
        }
        if (customerId == 0)
        {
            return;
        }
        CinemaHall* hall = FindHall(screening->GetHallId());
        if (hall == nullptr)
        {
            cout << "Cinema hall not found.\n";
            return;
        }
        bool addAnother = true;
        int ticketsAdded = 0;
        double totalPrice = 0;
        while (addAnother)
        {
            ShowSeatMap(*screening);
            int row;
            cout << "Row number: ";
            cin >> row;
            int number;
            cout << "Seat number: ";
            cin >> number;
            Seat* seat = hall->FindSeat(row, number);
            if (seat == nullptr)
            {
                cout << "This seat does not exist.\n";
            }
            else if (IsSeatOccupied(screeningId, row, number))
            {
                cout << "This seat is already occupied.\n";
            }
            else
            {
                double price = screening->GetBasePrice();
                if (seat->GetType() == VIP)
                {
                    price = price + 50;
                }

                int ticketId = NextTicketId();
                tickets.push_back(Ticket(ticketId, screeningId, customerId, row, number, price));
                ticketsAdded++;
                totalPrice = totalPrice + price;
                cout << "Ticket purchased successfully.\n";
                cout << "Ticket ID: " << ticketId << endl;
                cout << "Price: " << price << " UAH\n";
            }

            int answer;
            cout << "Add one more ticket? (1 - yes, 0 - no): ";
            cin >> answer;
            if (answer != 1)
            {
                addAnother = false;
            }
        }
        if (ticketsAdded > 0)
        {
            cout << "\nTickets purchased: " << ticketsAdded << endl;
            cout << "Total price: " << totalPrice << " UAH\n";
        }
    }

    void ReturnTicket()
    {
        int id;
        cout << "Enter ticket ID: ";
        cin >> id;
        Ticket* ticket = FindTicket(id);
        if (ticket == nullptr)
        {
            cout << "Ticket not found.\n";
            return;
        }
        if (!ticket->IsActive())
        {
            cout << "This ticket has already been returned.\n";
            return;
        }
        cout << "Ticket price: " << ticket->GetPrice() << " UAH\n";
        int answer;
        cout << "Confirm refund? (1 - yes, 0 - no): ";
        cin >> answer;
        if (answer == 1)
        {
            ticket->Refund();
            cout << "Ticket refunded. The seat is available again.\n";
        }
        else
        {
            cout << "Refund cancelled.\n";
        }
    }

    void ShowTickets() const
    {
        if (tickets.empty())
        {
            cout << "There are no tickets.\n";
            return;
        }
        for (int i = 0; i < static_cast<int>(tickets.size()); i++)
        {
            cout << "\nTicket ID: " << tickets[i].GetId() << endl;
            cout << "Screening ID: " << tickets[i].GetScreeningId() << endl;
            cout << "Customer ID: " << tickets[i].GetCustomerId() << endl;
            cout << "Seat: row " << tickets[i].GetRow()
                << ", number " << tickets[i].GetSeatNumber() << endl;
            cout << "Price: " << tickets[i].GetPrice() << " UAH\n";
            if (tickets[i].IsActive())
            {
                cout << "Status: Active\n";
            }
            else
            {
                cout << "Status: Refunded\n";
            }
        }
    }

    void ShowStatistics() const
    {
        int soldTickets = 0;
        int returnedTickets = 0;
        double revenue = 0;
        for (int i = 0; i < static_cast<int>(tickets.size()); i++)
        {
            if (tickets[i].IsActive())
            {
                soldTickets++;
                revenue = revenue + tickets[i].GetPrice();
            }
            else
            {
                returnedTickets++;
            }
        }
        cout << "\n========== CINEMA STATISTICS ==========" << endl;
        cout << "Movies: " << movies.size() << endl;
        cout << "Cinema halls: " << halls.size() << endl;
        cout << "Screenings: " << screenings.size() << endl;
        cout << "Customers: " << customers.size() << endl;
        cout << "Active tickets: " << soldTickets << endl;
        cout << "Returned tickets: " << returnedTickets << endl;
        cout << fixed << setprecision(2);
        cout << "Current revenue: " << revenue << " UAH\n";
    }

    void SaveData() const
    {
        ofstream movieFile("movies.txt");
        ofstream hallFile("halls.txt");
        ofstream screeningFile("screenings.txt");
        ofstream customerFile("customers.txt");
        ofstream ticketFile("tickets.txt");
        for (int i = 0; i < static_cast<int>(movies.size()); i++)
        {
            movieFile << movies[i].GetId() << '|'
                << movies[i].GetTitle() << '|'
                << static_cast<int>(movies[i].GetGenre()) << '|'
                << movies[i].GetDuration() << '|'
                << movies[i].GetYear() << '|'
                << movies[i].GetRating() << '|'
                << movies[i].GetDescription() << endl;
        }
        for (int i = 0; i < static_cast<int>(halls.size()); i++)
        {
            hallFile << halls[i].GetId() << '|'
                << halls[i].GetRows() << '|'
                << halls[i].GetSeatsInRow() << endl;
        }
        for (int i = 0; i < static_cast<int>(screenings.size()); i++)
        {
            screeningFile << screenings[i].GetId() << '|'
                << screenings[i].GetMovieId() << '|'
                << screenings[i].GetHallId() << '|'
                << screenings[i].GetDate() << '|'
                << screenings[i].GetTime() << '|'
                << screenings[i].GetBasePrice() << '|'
                << screenings[i].IsCancelled() << endl;
        }
        for (int i = 0; i < static_cast<int>(customers.size()); i++)
        {
            customerFile << customers[i].GetId() << '|'
                << customers[i].GetName() << '|'
                << customers[i].GetPhone() << endl;
        }
        for (int i = 0; i < static_cast<int>(tickets.size()); i++)
        {
            ticketFile << tickets[i].GetId() << '|'
                << tickets[i].GetScreeningId() << '|'
                << tickets[i].GetCustomerId() << '|'
                << tickets[i].GetRow() << '|'
                << tickets[i].GetSeatNumber() << '|'
                << tickets[i].GetPrice() << '|'
                << tickets[i].IsActive() << endl;
        }
    }

    void LoadData()
    {
        string line;
        vector<string> parts;
        ifstream movieFile("movies.txt");
        while (getline(movieFile, line))
        {
            parts = SplitLine(line);
            if (parts.size() == 7)
            {
                movies.push_back(Movie(stoi(parts[0]), parts[1],
                    static_cast<Genre>(stoi(parts[2])), stoi(parts[3]),
                    stoi(parts[4]), stod(parts[5]), parts[6]));
            }
        }
        ifstream hallFile("halls.txt");
        while (getline(hallFile, line))
        {
            parts = SplitLine(line);
            if (parts.size() == 3)
            {
                halls.push_back(CinemaHall(stoi(parts[0]), stoi(parts[1]), stoi(parts[2])));
            }
        }
        ifstream screeningFile("screenings.txt");
        while (getline(screeningFile, line))
        {
            parts = SplitLine(line);
            if (parts.size() == 7)
            {
                screenings.push_back(Screening(stoi(parts[0]), stoi(parts[1]),
                    stoi(parts[2]), parts[3], parts[4], stod(parts[5]), stoi(parts[6]) != 0));
            }
        }
        ifstream customerFile("customers.txt");
        while (getline(customerFile, line))
        {
            parts = SplitLine(line);
            if (parts.size() == 3)
            {
                customers.push_back(Customer(stoi(parts[0]), parts[1], parts[2]));
            }
        }
        ifstream ticketFile("tickets.txt");
        while (getline(ticketFile, line))
        {
            parts = SplitLine(line);
            if (parts.size() == 7)
            {
                tickets.push_back(Ticket(stoi(parts[0]), stoi(parts[1]),
                    stoi(parts[2]), stoi(parts[3]), stoi(parts[4]),
                    stod(parts[5]), stoi(parts[6]) != 0));
            }
        }
    }

public:
    Cinema()
    {
        LoadData();
    }

    void ShowMenuOption(string option) const
    {
        cout << "  |       " << option << "\n";
        cout << "  |                                                                                                          |\n";
    }

    void ShowMenuHeader(string menuName) const
    {
        cout << "\n\n\n"
            "  +==========================================================================================================+\n"
            "  |                                                                                                          |\n"
            "  |                                      CINEMA MANAGEMENT SYSTEM                                           |\n"
            "  |                                                                                                          |\n";
        cout << "  |  " << menuName << "  |\n";
        cout << "  |                                                                                                          |\n"
            "  +==========================================================================================================+\n\n";
    }

    void Run()
    {
        int choice;
        do
        {
            ClearConsole();
            ShowMenuHeader("MAIN MENU");
            cout << "  |                                                                                                          |\n"
                "  |       [1] ADMINISTRATOR                              [2] CASHIER                                         |\n"
                "  |                                                                                                          |\n"
                "  |           Manage movies, halls and screenings            Sell and return tickets                        |\n"
                "  |                                                                                                          |\n"
                "  |       [3] CUSTOMER                                   [0] SAVE DATA AND EXIT                              |\n"
                "  |                                                                                                          |\n"
                "  |           View movies, screenings and seats              Save all program information                   |\n"
                "  |                                                                                                          |\n"
                "  +==========================================================================================================+\n\n\n";
            cout << "                                      ENTER YOUR CHOICE: ";
            cin >> choice;

            if (choice == 1)
            {
                AdministratorMenu();
            }
            else if (choice == 2)
            {
                CashierMenu();
            }
            else if (choice == 3)
            {
                CustomerMenu();
            }
            else if (choice != 0)
            {
                cout << "\nInvalid menu item.\n";
                PauseConsole();
            }
        } while (choice != 0);

        SaveData();
        ClearConsole();
        cout << "\n\n\n";
        cout << "  +==========================================================================================================+\n";
        cout << "  |                                                                                                          |\n";
        cout << "  |                                  ALL DATA HAS BEEN SAVED                                                 |\n";
        cout << "  |                                                                                                          |\n";
        cout << "  |                                      THANK YOU! GOODBYE                                                  |\n";
        cout << "  |                                                                                                          |\n";
        cout << "  +==========================================================================================================+\n";
        PauseConsole();
    }

    void AdministratorMenu()
    {
        int choice;
        do
        {
            ClearConsole();
            ShowMenuHeader("ADMINISTRATOR MENU");
            ShowMenuOption("[1] Manage movies");
            ShowMenuOption("[2] Manage cinema halls");
            ShowMenuOption("[3] Manage screenings");
            ShowMenuOption("[4] Show customers");
            ShowMenuOption("[5] Show tickets");
            ShowMenuOption("[6] Statistics");
            ShowMenuOption("[0] Back to main menu");
            cout << "  +==========================================================================================================+\n";
            cout << "\n\n                                      ENTER YOUR CHOICE: ";
            cin >> choice;

            if (choice == 1)
            {
                ManageMovies();
            }
            else if (choice == 2)
            {
                ManageHalls();
            }
            else if (choice == 3)
            {
                ManageScreenings();
            }
            else if (choice == 4)
            {
                ShowCustomers();
                PauseConsole();
            }
            else if (choice == 5)
            {
                ShowTickets();
                PauseConsole();
            }
            else if (choice == 6)
            {
                ShowStatistics();
                PauseConsole();
            }
            else if (choice != 0)
            {
                cout << "Invalid menu item.\n";
                PauseConsole();
            }
        } while (choice != 0);
    }

    void CashierMenu()
    {
        int choice;
        do
        {
            ClearConsole();
            ShowMenuHeader("CASHIER MENU");
            ShowMenuOption("[1] Show screenings");
            ShowMenuOption("[2] Register customer");
            ShowMenuOption("[3] Sell tickets");
            ShowMenuOption("[4] Return ticket");
            ShowMenuOption("[5] Show all tickets");
            ShowMenuOption("[0] Back to main menu");
            cout << "  +==========================================================================================================+\n";
            cout << "\n\n                                      ENTER YOUR CHOICE: ";
            cin >> choice;

            if (choice == 1)
            {
                ShowScreeningList();
            }
            else if (choice == 2)
            {
                RegisterCustomer();
            }
            else if (choice == 3)
            {
                BuyTickets();
            }
            else if (choice == 4)
            {
                ReturnTicket();
            }
            else if (choice == 5)
            {
                ShowTickets();
            }
            else if (choice != 0)
            {
                cout << "Invalid menu item.\n";
            }

            if (choice != 0)
            {
                PauseConsole();
            }
        } while (choice != 0);
    }

    void CustomerMenu()
    {
        int choice;
        do
        {
            ClearConsole();
            ShowMenuHeader("CUSTOMER MENU");
            ShowMenuOption("[1] Show movies");
            ShowMenuOption("[2] Show screenings");
            ShowMenuOption("[3] Register");
            ShowMenuOption("[4] Buy tickets");
            ShowMenuOption("[0] Back to main menu");
            cout << "  +==========================================================================================================+\n";
            cout << "\n\n                                      ENTER YOUR CHOICE: ";
            cin >> choice;

            if (choice == 1)
            {
                ShowMovieList();
            }
            else if (choice == 2)
            {
                ShowScreeningList();
            }
            else if (choice == 3)
            {
                RegisterCustomer();
            }
            else if (choice == 4)
            {
                BuyTickets();
            }
            else if (choice != 0)
            {
                cout << "Invalid menu item.\n";
            }

            if (choice != 0)
            {
                PauseConsole();
            }
        } while (choice != 0);
    }
};

int main()
{
#ifdef _WIN32
    system("mode con: cols=120 lines=40");
    ShowWindow(GetConsoleWindow(), SW_MAXIMIZE);
#endif
    Cinema cinema;
    cinema.Run();
}
