#include <iostream>
#include <string>
#include <limits>
using namespace std;

class Vokzal {
private:
    string stationName;     // Наименование станции
    double ticketPrice;     // Стоимость билета
    int totalSeats;         // Общее число мест
    int soldTickets;        // Число проданных билетов

public:
    // --- Конструктор по умолчанию ---
    Vokzal() : stationName(""), ticketPrice(0.0), totalSeats(0), soldTickets(0) {}

    // --- Методы для записи данных ---
    void setStationName(const string& name) { stationName = name; }

    void setTicketPrice(double price) {
        ticketPrice = price;
    }

    void setTotalSeats(int seats) {
        totalSeats = seats;
    }

    void setSoldTickets(int sold) {
        soldTickets = sold;
    }

    // --- Метод для подсчета общей стоимости непроданных билетов ---
    double calcUnsoldTicketsValue() const {
        int unsold = totalSeats - soldTickets;
        return unsold * ticketPrice;
    }

    // --- Метод для вывода информации ---
    void printInfo() const {
        cout << "\nИнформация о станции:\n";
        cout << "Название станции: " << stationName << endl;
        cout << "Цена билета: " << ticketPrice << " руб.\n";
        cout << "Всего мест: " << totalSeats << endl;
        cout << "Продано билетов: " << soldTickets << endl;
        cout << "Непроданных билетов: " << (totalSeats - soldTickets) << endl;
        cout << "Общая стоимость непроданных билетов: "
            << calcUnsoldTicketsValue() << " руб.\n";
    }
};

// --- Функции для безопасного ввода ---
double inputPositiveDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        cin >> value;

        if (cin.fail() || value < 0) {
            cout << "Ошибка: введите неотрицательное число!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else {
            return value;
        }
    }
}

int inputPositiveInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;

        if (cin.fail() || value <= 0) {
            cout << "Ошибка: введите положительное целое число!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else {
            return value;
        }
    }
}

int inputSoldTickets(const string& prompt, int totalSeats) {
    int sold;
    while (true) {
        cout << prompt;
        cin >> sold;

        if (cin.fail() || sold < 0 || sold > totalSeats) {
            cout << "Ошибка: количество проданных билетов должно быть от 0 до "
                << totalSeats << "!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else {
            return sold;
        }
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    Vokzal v;

    string name;
    cout << "Введите название станции: ";
    cin >> name;
    v.setStationName(name);

    double price = inputPositiveDouble("Введите цену билета: ");
    v.setTicketPrice(price);

    int total = inputPositiveInt("Введите общее количество мест: ");
    v.setTotalSeats(total);

    int sold = inputSoldTickets("Введите количество проданных билетов: ", total);
    v.setSoldTickets(sold);

    v.printInfo();

    return 0;
}
