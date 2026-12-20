/**
 * @file    converter.h
 * @brief   Простой класс для конвертации чисел в разные системы счисления.
 */

#pragma once
#include <map>
#include <string>


/**
 * @brief  Класс для конвертации чисел.
 *
 * Класс конвертирует числа из исходной системы счисления
 * во все заданные основания (по умолчанию 2, 8, 10, 16).
 *
 * @note   Числа должный быть целочисленными.
 *
 * @author Author
 * @version 1.0
 *
 * @code
 * Converter converter(args.number);
 * converter.toInt();
 * converter.printAllBases();
 * @endcode
 */
class Converter
{
public:
    /**
     * @brief Конструкто класса по умолчанию
     */
    Converter();
    /**
     * @brief Конструкто класса для явного указания исходного числа
     * @param originStr Исходного число в виде строки
     * @param originBase Основание системы счисления числа
     */
    Converter(const std::string &originStr, int originBase = 10);

    /**
     * @brief Проверка на соответствие алфавиту системы счисления
     * @return true, если число корректно
     */
    bool isValid();

    /**
     * @brief Проверка на соответствие алфавиту системы счисления
     * @param str Проверяемое число
     * @return true, если число корректно
     */
    bool validateString(const std::string &str);

    /**
     * @brief Преобразование хранимого числа в десятичную систему счисления
     * @return Число в виде значения int
     */
    int toInt();

    /**
     * @brief Основание хранимого числа
     * @return Основание в виде значения int
     */
    int getBase();

    /**
     * @brief Преобразование хранимого числа в заданное основание
     * @return Строковое представление числа в заданном основании
     */
    std::string convertToBaseString(int toBase);

    /**
     * @brief Распечатка хранимого числа во всех заданных основаниях
     */
    void printAllBases();

private:
    const std::string alphabet;       ///< Алфавит систем счисления
    std::string numStr;                ///< Хранимое число для преобразования

    std::map<char,int> orders;         ///< Соответствие алфавита степеням основания
    std::map<int,std::string> prefixes;///< Префиксы заданных систем счисления

    int base;                          ///< Система счисления хранимого числа
    int number;                        ///< Хранимое число в дестятичной системе счисления

    bool valid;                        ///< Корректность хранимого числа
};
