#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <string>
using namespace std;

int monthDays[12] = {31, 28, 31, 30, 31, 30,
                     31, 31, 30, 31, 30, 31};

string months[12] = {"Ocak", "Şubat", "Mart", "Nisan", "Mayıs", "Haziran",
                     "Temmuz", "Ağustos", "Eylül", "Ekim", "Kasım", "Aralık"};

bool isLeapYear(int year) {
    return ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0));
}

int getWeekday(int day, int month, int year) {
    if (month < 3) {
        month += 12;
        year--;
    }
    int k = year % 100;
    int j = year / 100;
    int h = (day + (13 * (month + 1)) / 5 + k + k/4 + j/4 + 5*j) % 7;
    return ((h + 6) % 7) + 1; // Pazartesi = 1
}

void printCalendar(int month, int year) {
    cout << "\n📅 " << months[month - 1] << " " << year << endl;
    cout << " P  S  Ç  P  C  C  P\n";

    if (month == 2 && isLeapYear(year))
        monthDays[1] = 29;
    else
        monthDays[1] = 28;

    int startDay = getWeekday(1, month, year);
    for (int i = 1; i < startDay; i++)
        cout << "   ";

    int totalDays = monthDays[month - 1];
    for (int day = 1; day <= totalDays; day++) {
        cout << setw(2) << day << " ";
        if ((day + startDay - 1) % 7 == 0)
            cout << endl;
    }
    cout << endl;
}

int main() {
    // Kullanıcıdan ay ve yıl al
    int month, year;
    cout << "Ay (1-12): ";
    cin >> month;
    cout << "Yıl: ";
    cin >> year;

    // Çalışan programı yeni pencerede tekrar başlat
    string cmd = "start cmd /k \"TakvimUygulamasi.exe " + to_string(month) + " " + to_string(year) + "\"";
    system(cmd.c_str());
    return 0;
}
