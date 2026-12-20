#include <algorithm>
#include <iostream>
#include <locale.h>
#include <libintl.h>
#include "converter.h"

#define _(STRING) gettext(STRING)
#define N_(STRING) (STRING)

Converter::Converter(const std::string &originStr, int originBase) :
    alphabet("0123456789abcdefghijklmnopqrstuvwxyz"),
    numStr(originStr),
    base(originBase),
    number(-1),
    valid(false)
{
    prefixes[2] = "b";
    prefixes[8] = "o";
    prefixes[10] = "";
    prefixes[16] = "0x";

    for (size_t i = 0; i < alphabet.size(); i++)
    {
        orders.insert(std::pair<char,int>(alphabet[i], i));
    }

    if (validateString(originStr))
        toInt();
}

Converter::Converter() : Converter("")
{}

bool Converter::isValid()
{
    return valid;
}

int Converter::getBase()
{
    return base;
}

bool Converter::validateString(const std::string &str)
{
    base = 10;
    size_t prefixlen = 0;
    for (const auto &pair : prefixes)
    {
        if (pair.first == 10)
            continue;

        if (str.substr(0, pair.second.length()) == pair.second)
        {
            base = pair.first;
            break;
        }
    }

    prefixlen = prefixes[base].length();

    if (prefixlen == str.length())
        return (valid = false);

    std::string allowed = alphabet.substr(0, base);
    for (size_t i = prefixlen; i < str.length(); i++)
    {
        if (allowed.find(str[i]) == std::string::npos)
            return (valid = false);
    }

    return (valid = true);
}

int Converter::toInt()
{
    if (!valid)
        return -1;

    int sum = 0, basepow = 1;
    int prefixlen = prefixes[base].length();

    for (int i = numStr.length() - 1; i >= prefixlen; i--)
    {
        sum += basepow * orders[numStr[i]];
        basepow *= base;
    }

    return (number = sum);
}

std::string Converter::convertToBaseString(int toBase)
{
    int i;
    int num = number;
    std::string convStr;

    if (num == 0){
        convStr.push_back('0');
    }

    while (num > 0)
    {
        int div = num % toBase;
        convStr.push_back(alphabet[div]);
        num = num / toBase;
    }

    std::string prefix = prefixes[toBase];
    std::reverse(std::begin(prefix), std::end(prefix));

    convStr += prefix;
    std::reverse(std::begin(convStr), std::end(convStr));

    return convStr;
}

void Converter::printAllBases()
{
    if (!valid)
        return;

    for (auto it = prefixes.begin(); it != prefixes.end(); ++it)
    {
        if ((*it).first == base)
            continue;

        std::string converted = convertToBaseString((*it).first);
        std::cout << _("Base ") << (*it).first << ": "
                  << converted << std::endl;
    }
}
