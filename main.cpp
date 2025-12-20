#include <iostream>
#include <algorithm>
#include <fstream>
#include "include/TRAIN.h"
#include <string>
#include <sstream>
#include <cctype>

using namespace std;

// Функция для сравнения поездов по пункту назначения (для сортировки)
bool compareByDestination(const TRAIN& a, const TRAIN& b) {
    return a.GetDestination() < b.GetDestination();
}

// Функция для сравнения времени (используем публичные методы доступа)
bool compareByTime(const TRAIN& train, int hours, int minutes) {
    TRAIN::Time trainTime = train.GetDepartureTime();
    if (trainTime.hours > hours) return true;
    if (trainTime.hours == hours && trainTime.minutes > minutes) return true;
    return false;
}

// Функция для автоматической сортировки массива
void sortTrains(TRAIN trains[], int& count) {
    sort(trains, trains + count, compareByDestination);
}

// Функция для удаления поезда по индексу
void removeTrain(TRAIN trains[], int& count, int index) {
    if (index < 0 || index >= count) {
        throw out_of_range("Неверный индекс поезда");
    }

    // Сдвигаем все элементы после удаляемого
    for (int i = index; i < count - 1; i++) {
        trains[i] = trains[i + 1];
    }
    count--;
}

// Функция для сохранения расписания в файл
void saveScheduleToFile(const TRAIN trains[], int count, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Не удалось открыть файл для записи: " + filename);
    }

    file << count << endl; // Сохраняем количество поездов
    for (int i = 0; i < count; i++) {
        trains[i].SaveToFile(file);
    }

    file.close();
    cout << "Расписание сохранено в файл: " << filename << endl;
}

// Функция для загрузки расписания из файла
void loadScheduleFromFile(TRAIN trains[], int& count, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Не удалось открыть файл для чтения: " + filename);
    }

    file >> count;
    file.ignore(); // Игнорируем символ новой строки

    if (count > 10) {
        throw runtime_error("Слишком много поездов в файле. Максимум: 10");
    }

    for (int i = 0; i < count; i++) {
        trains[i].LoadFromFile(file);
    }

    file.close();
    cout << "Расписание загружено из файла: " << filename << endl;

    // Сортируем загруженные данные
    sortTrains(trains, count);
}

int main()
{
    const int MAX_TRAINS = 10;
    TRAIN trains[MAX_TRAINS];
    int k_trns = 0;
    int run = 1;
    int cmd = 0;
    const string filename = "schedule.txt";

    while (run == 1)
    {
        cout << "\n=== МЕНЮ ===" << endl;
        cout << "1 - Добавить поезд" << endl;
        cout << "2 - Показать расписание" << endl;
        cout << "3 - Удалить поезд" << endl;
        cout << "4 - Найти поезда после указанного времени" << endl;
        cout << "5 - Сохранить расписание в файл" << endl;
        cout << "6 - Загрузить расписание из файла" << endl;
        cout << "7 - Посчитать количесвто слов в файле" << endl;
        cout << "0 - Выход" << endl;
        cout << "Выберите команду: ";
        cin >> cmd;

        try {
            switch(cmd)
            {
                case 0:
                    run = 0;
                    break;
                case 1:
                    if (k_trns < MAX_TRAINS) {
                        cin >> trains[k_trns];
                        cout << "Добавлен поезд: " << trains[k_trns] << endl;
                        k_trns++;
                        // Автоматическая сортировка после добавления
                        sortTrains(trains, k_trns);
                        cout << "Поезда отсортированы по алфавиту!" << endl;
                    } else {
                        cout << "Достигнут лимит поездов!" << endl;
                    }
                    break;
                case 2:
                    if (k_trns == 0) {
                        cout << "Расписание пусто!" << endl;
                    } else {
                        cout << "\n=== РАСПИСАНИЕ (отсортировано по алфавиту) ===" << endl;
                        for(int i = 0; i < k_trns; i++){
                            cout << i+1 << ". " << trains[i] << endl;
                        }
                    }
                    break;
                case 3:
                    if (k_trns == 0) {
                        cout << "Расписание пусто! Нечего удалять." << endl;
                    } else {
                        cout << "\n=== ТЕКУЩЕЕ РАСПИСАНИЕ ===" << endl;
                        for(int i = 0; i < k_trns; i++){
                            cout << i+1 << ". " << trains[i] << endl;
                        }

                        int index;
                        cout << "Введите номер поезда для удаления (1-" << k_trns << "): ";
                        cin >> index;

                        if (cin.fail() || index < 1 || index > k_trns) {
                            cout << "Неверный номер поезда!" << endl;
                            cin.clear();
                            cin.ignore(10000, '\n');
                        } else {
                            TRAIN deletedTrain = trains[index - 1]; // Сохраняем для сообщения
                            removeTrain(trains, k_trns, index - 1);
                            cout << "Поезд удален: " << deletedTrain << endl;

                            // После удаления массив остается отсортированным
                            cout << "Расписание обновлено!" << endl;
                        }
                    }
                    break;
                case 4:
                    if (k_trns == 0) {
                        cout << "Расписание пусто!" << endl;
                    } else {
                        int search_hours, search_minutes;
                        cout << "Введите время для поиска (формат ЧЧ ММ): ";
                        cin >> search_hours >> search_minutes;

                        // Проверка корректности введенного времени
                        if (search_hours < 0 || search_hours > 23 ||
                            search_minutes < 0 || search_minutes > 59) {
                            cout << "Неверный формат времени!" << endl;
                            break;
                        }

                        bool found = false;
                        cout << "\n=== ПОЕЗДА ОТПРАВЛЯЮЩИЕСЯ ПОСЛЕ "
                             << search_hours << ":"
                             << (search_minutes < 10 ? "0" : "") << search_minutes
                             << " ===" << endl;

                        for(int i = 0; i < k_trns; i++) {
                            if (compareByTime(trains[i], search_hours, search_minutes)) {
                                cout << "- " << trains[i] << endl;
                                found = true;
                            }
                        }

                        if (!found) {
                            cout << "Поездов, отправляющихся после указанного времени, не найдено." << endl;
                        }
                    }
                    break;
                case 5:
                    if (k_trns == 0) {
                        cout << "Расписание пусто! Нечего сохранять." << endl;
                    } else {
                        saveScheduleToFile(trains, k_trns, filename);
                    }
                    break;
                case 6:
                    loadScheduleFromFile(trains, k_trns, filename);
                    break;
                case 7: {
                    std::string count_filename;
                    std::cout << "Введите имя файла: ";
                    std::cin >> count_filename;

                    std::ifstream file(count_filename);
                    if (!file.is_open()) {
                        std::cerr << "Ошибка открытия файла!" << std::endl;
                        break;  // Используем break вместо return 1
                    }

                    int wordCount = 0;
                    std::string line;

                    while (std::getline(file, line)) {
                        std::istringstream iss(line);
                        std::string word;

                        while (iss >> word) {
                            // Очищаем слово от знаков препинания в начале и конце
                            while (!word.empty() && std::ispunct(static_cast<unsigned char>(word.back()))) {
                                word.pop_back();
                            }
                            while (!word.empty() && std::ispunct(static_cast<unsigned char>(word.front()))) {
                                word.erase(0, 1);
                            }

                            // Подсчитываем только буквы (игнорируя цифры и другие символы)
                            int letterCount = 0;
                            for (char c : word) {
                                if (std::isalpha(static_cast<unsigned char>(c))) {
                                    letterCount++;
                                }
                            }

                            // Если слово состоит не более чем из 4 букв
                            if (letterCount > 0 && letterCount <= 4) {
                                wordCount++;
                            }
                        }
                    }

                    file.close();

                    std::cout << "Количество слов, состоящих не более чем из 4 букв: " << wordCount << std::endl;
                    break;
                }
                    default:
                        cout << "Неверная команда!" << endl;
                            }
                        } catch (const exception& e) {
                            cout << "Ошибка: " << e.what() << endl;
                            cin.clear();
                            cin.ignore(10000, '\n');
                        }
                    }


    // Автоматическое сохранение при выходе
    if (k_trns > 0) {
        try {
            saveScheduleToFile(trains, k_trns, "autosave.txt");
        } catch (const exception& e) {
            cout << "Не удалось выполнить автосохранение: " << e.what() << endl;
        }
    }

    return 0;
}
