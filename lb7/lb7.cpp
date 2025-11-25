#include <iostream>
#include <stdexcept>
#include <cmath>

using namespace std;

//структура дати
struct Date {
    int year;
    int month;
    int day;
};

//власні виключення

//порожній клас
class MyDateExceptionEmpty {};

//клас із параметрами
class MyDateExceptionParams {
public:
    string message;
    MyDateExceptionParams(string msg) : message(msg) {}
};

//спадкоємець std::exception
class MyDateExceptionStd : public std::exception {
    string msg;
public:
    MyDateExceptionStd(string m) : msg(m) {}
    const char* what() const noexcept override {
        return msg.c_str();
    }
};

//допоміжні функції

bool isLeap(int y) {
    return (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0);
}

int daysInMonth(int y, int m) {
    static int d[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
    if (m == 2 && isLeap(y))
        return 29;
    return d[m - 1];
}

long long toDays(const Date& dt) {
    long long days = dt.year * 365 + (dt.year / 4) - (dt.year / 100) + (dt.year / 400);
    for (int i = 1; i < dt.month; i++)
        days += daysInMonth(dt.year, i);
    days += dt.day;
    return days;
}

//без специфікації

int diff_no_spec(const Date& a, const Date& b) {
    if (a.year <= 0 || b.year <= 0)
        throw runtime_error("Некоректний рік (<=0)");

    if (a.month < 1 || a.month > 12 || b.month < 1 || b.month > 12)
        throw invalid_argument("Некоректний місяць");

    if (a.day < 1 || a.day > daysInMonth(a.year, a.month))
        throw out_of_range("Некоректний день для першої дати");

    if (b.day < 1 || b.day > daysInMonth(b.year, b.month))
        throw out_of_range("Некоректний день для другої дати");

    return abs(toDays(a) - toDays(b));
}

//специфікація throw()

int diff_throw_empty(const Date& a, const Date& b) throw() {
    if (a.year < 0) {
        throw logic_error("throw() протестований — виключення кинуто");
    }
    return abs(toDays(a) - toDays(b));
}

//специфікація конкретного виключення

int diff_throw_std(const Date& a, const Date& b) throw(invalid_argument) {
    if (a.month < 1 || a.month > 12)
        throw invalid_argument("Перший місяць некоректний!");

    if (b.month < 1 || b.month > 12)
        throw invalid_argument("Другий місяць некоректний!");

    return abs(toDays(a) - toDays(b));
}

//ласні виключення

int diff_throw_custom_empty(const Date& a, const Date& b) throw(MyDateExceptionEmpty) {
    if (a.year <= 0 || b.year <= 0)
        throw MyDateExceptionEmpty();
    return abs(toDays(a) - toDays(b));
}

int diff_throw_custom_params(const Date& a, const Date& b) throw(MyDateExceptionParams) {
    if (a.day < 1 || a.day > 31)
        throw MyDateExceptionParams("Некоректний день у першій даті");
    return abs(toDays(a) - toDays(b));
}

int diff_throw_custom_std(const Date& a, const Date& b) throw(MyDateExceptionStd) {
    if (b.day < 1 || b.day > 31)
        throw MyDateExceptionStd("Некоректний день у другій даті");
    return abs(toDays(a) - toDays(b));
}

int main() {
    setlocale(LC_ALL, "ukr");

    Date d1, d2;

    cout << "=== Введення дат ===\n";

    cout << "Введiть першу дату (рiк мiсяць день):"<<endl;
    cin >> d1.year >> d1.month >> d1.day;

    cout << "Введiть другу дату (рiк мiсяць день):"<<endl;
    cin >> d2.year >> d2.month >> d2.day;

    cout << "\n=== ТЕСТУВАННЯ ВИКЛЮЧЕНЬ ===\n\n";

    //без специфікації
    try {
        cout << "1. diff_no_spec = " << diff_no_spec(d1, d2) << endl;
    }
    catch (exception& e) {
        cout << "Перехоплено стандартне виключення: " << e.what() << endl;
    }

    //throw()
    try {
        cout << "2. diff_throw_empty = " << diff_throw_empty(d1, d2) << endl;
    }
    catch (...) {
        cout << "Перехоплено виключення у throw()" << endl;
    }

    //конкретна специфікація std::invalid_argument
    try {
        cout << "3. diff_throw_std = " << diff_throw_std(d1, d2) << endl;
    }
    catch (invalid_argument& e) {
        cout << "invalid_argument: " << e.what() << endl;
    }

    //власний порожній клас
    try {
        cout << "4. diff_throw_custom_empty = " << diff_throw_custom_empty(d1, d2) << endl;
    }
    catch (MyDateExceptionEmpty&) {
        cout << "Перехоплено MyDateExceptionEmpty\n";
    }

    //власний клас з параметрами
    try {
        cout << "5. diff_throw_custom_params = " << diff_throw_custom_params(d1, d2) << endl;
    }
    catch (MyDateExceptionParams& e) {
        cout << "Перехоплено MyDateExceptionParams: " << e.message << endl;
    }

    //власне виключення — спадкоємець std::exception
    try {
        cout << "6. diff_throw_custom_std = " << diff_throw_custom_std(d1, d2) << endl;
    }
    catch (MyDateExceptionStd& e) {
        cout << "Перехоплено MyDateExceptionStd: " << e.what() << endl;
    }

    cout << "\nНатиснiть Enter для виходу...";
    cin.ignore();
    cin.get();

    return 0;
}
