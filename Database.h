#pragma once
#include "BankAccount.h"
#include <vector>
#include <string>

class Database {
private:
    std::vector<BankAccount> accounts;

    // Вывод шапки таблицы
    void printHeader() const;

public:
    // Загрузка / сохранение
    bool loadFromFile(const std::string& filename);
    bool saveToFile(const std::string& filename) const;

    // Просмотр
    void display() const;

    // CRUD
    void addRecord();
    bool deleteRecord(int index);

    // Сортировка по расчётному номеру (*)
    void sortByAccountNumber();

    // Поиск по расчётному номеру (*)
    void searchByAccountNumber(const std::string& number) const;

    // Выборка по диапазону дат открытия (**)
    void selectByDateRange(const CDate& from, const CDate& to) const;

    // Задача 1: список клиентов для пролонгации
    void findClientsForProlongation(const CDate& today) const;

    // Задача 2: прогнозная копия БД через m месяцев
    void createForecastDB(int months, const std::string& filename) const;

    int size() const { return static_cast<int>(accounts.size()); }
};
