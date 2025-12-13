#include "../include/TRAIN.h"
#include <iostream>
using namespace std;

// Исправлен порядок инициализации (должен соответствовать объявлению в классе)
TRAIN::TRAIN() : Destination(""), TrainNumber(0), DepartureTime(0, 0)
{
    //ctor
}

// Новый конструктор для загрузки из файла
TRAIN::TRAIN(const string& dest, int number, const Time& time)
    : Destination(dest), TrainNumber(number), DepartureTime(time)
{
}

TRAIN::~TRAIN()
{
    //dtor
}

// Оператор присваивания для TRAIN
TRAIN& TRAIN::operator=(const TRAIN& other) {
    if (this != &other) {
        Destination = other.Destination;
        TrainNumber = other.TrainNumber;
        DepartureTime = other.DepartureTime;
    }
    return *this;
}

// Сохранение в файл
void TRAIN::SaveToFile(ofstream& file) const {
    file << Destination << endl;
    file << TrainNumber << endl;
    file << DepartureTime.hours << " " << DepartureTime.minutes << endl;
}

// Загрузка из файла
void TRAIN::LoadFromFile(ifstream& file) {
    getline(file, Destination);

    string numberStr;
    getline(file, numberStr);
    TrainNumber = stoi(numberStr);

    int hours, minutes;
    file >> hours >> minutes;
    file.ignore(); // Игнорируем символ новой строки

    DepartureTime = Time(hours, minutes);
}

ostream& operator<<(ostream& os, const TRAIN& train) {
    os << "Поезд №" << train.TrainNumber
       << " до станции '" << train.Destination
       << "' отправляется в " << train.DepartureTime;
    return os;
}

istream& operator>>(istream& is, TRAIN& train) {
    try {
        cout << "Введите номер поезда: ";
        is >> train.TrainNumber;
        if (is.fail() || train.TrainNumber <= 0) {
            throw invalid_argument("Номер поезда должен быть положительным числом");
        }
        is.ignore(); // очищаем буфер

        cout << "Введите пункт назначения: ";
        getline(is, train.Destination);
        if (train.Destination.empty()) {
            throw invalid_argument("Пункт назначения не может быть пустым");
        }

        cout << "Введите время отправления (формат ЧЧ:ММ): ";
        is >> train.DepartureTime; // Здесь вызовется operator>> для Time

    } catch (const exception& e) {
        cout << "Ошибка ввода: " << e.what() << endl;
        is.clear();
        is.ignore(10000, '\n');
        throw; // Перебрасываем исключение дальше
    }

    return is;
}

void TRAIN::SetDestination(string Destination1)
{
    if (Destination1.empty()) {
        throw invalid_argument("Пункт назначения не может быть пустым");
    }
    Destination = Destination1;
}

void TRAIN::SetTrainNumber(int TrainNumber1)
{
    if (TrainNumber1 <= 0) {
        throw invalid_argument("Номер поезда должен быть положительным числом");
    }
    TrainNumber = TrainNumber1;
}

void TRAIN::SetTime(int hours, int minutes)
{
    // Создаем временный объект Time для проверки
    // Если время невалидное, конструктор выбросит исключение
    Time tempTime(hours, minutes);
    DepartureTime = tempTime;
}

string TRAIN::GetDestination() const
{
    return Destination;
}

int TRAIN::GetTrainNumber() const
{
    return TrainNumber;
}

TRAIN::Time TRAIN::GetDepartureTime() const
{
    return DepartureTime;
}
