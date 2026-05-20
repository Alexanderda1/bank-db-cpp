#pragma once
#include "CDate.h"
#include <string>
#include <iostream>
#include <iomanip>

class BankAccount {
public:
    std::string accountNumber; // Расчётный номер (ключевое поле*)
    std::string clientName;    // ФИО клиента
    float       balance;       // Сумма на счёту
    float       interestRate;  // Процентная ставка, % годовых
    CDate       openDate;      // Дата открытия счёта (**)
    bool        hasCard;       // Привязана ли карта

    BankAccount()
        : balance(0.0f), interestRate(0.0f), hasCard(false) {}

    BankAccount(const std::string& num, const std::string& name,
                float bal, float rate, const CDate& date, bool card)
        : accountNumber(num), clientName(name), balance(bal),
          interestRate(rate), openDate(date), hasCard(card) {}

    void printRow(int index) const {
        std::cout
            << std::setw(4)  << std::right << index               << " | "
            << std::setw(22) << std::left  << accountNumber        << " | "
            << std::setw(28) << std::left  << clientName           << " | "
            << std::setw(13) << std::right
                << std::fixed << std::setprecision(2) << balance   << " | "
            << std::setw(6)  << std::right << interestRate         << "% | "
            << std::setw(10) << std::left  << openDate.toString()  << " | "
            << (hasCard ? "Да " : "Нет") << "\n";
    }
};
