#include "Database.h"
#include <iostream>
#include <string>
#include <chrono>
#include <ctime>
#include <windows.h>

// ── Получить текущую дату через chrono ───────────────────────────────────────
static CDate getTodayDate() {
    auto now  = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm tm{};
    localtime_s(&tm, &t);
    return CDate(
        static_cast<unsigned short>(tm.tm_year + 1900),
        static_cast<unsigned short>(tm.tm_mon  + 1),
        static_cast<unsigned short>(tm.tm_mday)
    );
}

// ── Ввод целого числа ────────────────────────────────────────────────────────
static int inputInt(const std::string& prompt) {
    std::string line;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, line);
        try {
            int v = std::stoi(line);
            return v;
        } catch (...) {
            std::cout << "  Введите целое число.\n";
        }
    }
}

// ── Ввод даты (ДД.ММ.ГГГГ) ──────────────────────────────────────────────────
static CDate inputDate(const std::string& prompt) {
    CDate d;
    std::string line;
    while (true) {
        std::cout << prompt << " (ДД.ММ.ГГГГ): ";
        std::getline(std::cin, line);
        if (sscanf_s(line.c_str(), "%hu.%hu.%hu", &d.day, &d.month, &d.year) == 3
            && d.day >= 1 && d.day <= 31
            && d.month >= 1 && d.month <= 12
            && d.year >= 1900 && d.year <= 2100)
            return d;
        std::cout << "  Неверный формат. Попробуйте снова.\n";
    }
}

// ── Меню ────────────────────────────────────────────────────────────────────
static void printMenu() {
    std::cout << "\n========================================\n";
    std::cout << "   СУБД \"Банковские счета\" (Вар. 11)\n";
    std::cout << "========================================\n";
    std::cout << "  1. Загрузить БД из файла\n";
    std::cout << "  2. Просмотреть БД\n";
    std::cout << "  3. Добавить запись\n";
    std::cout << "  4. Удалить запись\n";
    std::cout << "  5. Сохранить БД в файл\n";
    std::cout << "  6. Сортировать по расчётному номеру\n";
    std::cout << "  7. Поиск по расчётному номеру\n";
    std::cout << "  8. Выборка по диапазону дат открытия\n";
    std::cout << "  9. [Задача 1] Клиенты для пролонгации\n";
    std::cout << " 10. [Задача 2] Прогнозная копия БД\n";
    std::cout << "  0. Выход\n";
    std::cout << "========================================\n";
    std::cout << "Выбор: ";
}

// ── main ─────────────────────────────────────────────────────────────────────
int main() {
    // UTF-8 в консоли Windows
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // Текущая дата определяется один раз при запуске (по заданию)
    const CDate today = getTodayDate();

    std::cout << "Система управления базой данных \"Банковские счета\"\n";
    std::cout << "Текущая дата: " << today.toString() << "\n";

    Database db;
    std::string choice;

    while (true) {
        printMenu();
        std::getline(std::cin, choice);

        if (choice == "0") {
            std::cout << "До свидания!\n";
            break;
        }
        else if (choice == "1") {
            std::string filename;
            std::cout << "  Имя файла [database.txt]: ";
            std::getline(std::cin, filename);
            if (filename.empty()) filename = "database.txt";
            db.loadFromFile(filename);
        }
        else if (choice == "2") {
            db.display();
        }
        else if (choice == "3") {
            db.addRecord();
        }
        else if (choice == "4") {
            if (db.size() == 0) { std::cout << "  БД пуста.\n"; continue; }
            db.display();
            int idx = inputInt("  Номер записи для удаления: ");
            db.deleteRecord(idx);
        }
        else if (choice == "5") {
            std::string filename;
            std::cout << "  Имя файла [database.txt]: ";
            std::getline(std::cin, filename);
            if (filename.empty()) filename = "database.txt";
            db.saveToFile(filename);
        }
        else if (choice == "6") {
            db.sortByAccountNumber();
        }
        else if (choice == "7") {
            std::string num;
            std::cout << "  Расчётный номер для поиска: ";
            std::getline(std::cin, num);
            db.searchByAccountNumber(num);
        }
        else if (choice == "8") {
            CDate from = inputDate("  Начало диапазона");
            CDate to   = inputDate("  Конец диапазона");
            if (to < from) std::swap(from, to);
            db.selectByDateRange(from, to);
        }
        else if (choice == "9") {
            db.findClientsForProlongation(today);
        }
        else if (choice == "10") {
            int m = inputInt("  Количество месяцев вперёд: ");
            if (m <= 0) { std::cout << "  Количество месяцев должно быть > 0.\n"; continue; }
            std::string filename;
            std::cout << "  Имя файла для прогноза [forecast.txt]: ";
            std::getline(std::cin, filename);
            if (filename.empty()) filename = "forecast.txt";
            db.createForecastDB(m, filename);
        }
        else {
            std::cout << "  Неизвестная команда. Введите число от 0 до 10.\n";
        }
    }

    return 0;
}
