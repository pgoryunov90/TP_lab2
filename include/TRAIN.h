#ifndef TRAIN_H
#define TRAIN_H

#include <iostream>
#include <string>
#include <stdexcept>
#include <fstream>

using namespace std;

class TRAIN
{
    public:
        struct Time {
            int hours;
            int minutes;
            Time(int h = 0, int m = 0) : hours(h), minutes(m) {
                if (h < 0 || h > 23) {
                    throw invalid_argument("Часы должны быть в диапазоне 0-23");
                }
                if (m < 0 || m > 59) {
                    throw invalid_argument("Минуты должны быть в диапазоне 0-59");
                }
            }

            // Оператор присваивания для Time
            Time& operator=(const Time& other) {
                if (this != &other) {
                    hours = other.hours;
                    minutes = other.minutes;
                }
                return *this;
            }

            friend ostream& operator<<(ostream& os, const Time& time) {
                os << time.hours << ":" << (time.minutes < 10 ? "0" : "") << time.minutes;
                return os;
            }

            friend istream& operator>>(istream& is, Time& time) {
                char colon;
                is >> time.hours >> colon >> time.minutes;

                // Проверка формата времени
                if (is.fail()) {
                    throw invalid_argument("Неверный формат времени");
                }

                // Проверка разделителя
                if (colon != ':') {
                    throw invalid_argument("Неверный формат. Используйте ЧЧ:ММ");
                }

                // Проверка диапазонов
                if (time.hours < 0 || time.hours > 23) {
                    throw out_of_range("Часы должны быть от 0 до 23");
                }
                if (time.minutes < 0 || time.minutes > 59) {
                    throw out_of_range("Минуты должны быть от 0 до 59");
                }

                return is;
            }
        };

    private:
        string Destination;
        int TrainNumber;
        Time DepartureTime;

    public:
        TRAIN();
        TRAIN(const string& dest, int number, const Time& time); // Новый конструктор
        virtual ~TRAIN();

        // Оператор присваивания для TRAIN
        TRAIN& operator=(const TRAIN& other);

        void SetDestination(string Destination1);
        void SetTrainNumber(int TrainNumber1);
        void SetTime(int hours, int minutes);

        // Методы доступа к полям
        string GetDestination() const;
        int GetTrainNumber() const;
        Time GetDepartureTime() const;

        // Методы для работы с файлом
        void SaveToFile(ofstream& file) const;
        void LoadFromFile(ifstream& file);

        friend ostream& operator<<(ostream& os, const TRAIN& train);
        friend istream& operator>>(istream& is, TRAIN& train);
};

#endif // TRAIN_H
