#include <check.h>
#include <stdint.h>
#include "converter.h"


#suite Full functionality check
#tcase Validation number structure
#test binary_check
    Converter converter;
    ck_assert_int_eq(converter.validateString("b0"), true);
    ck_assert_int_eq(converter.validateString("b1"), true);
    ck_assert_int_eq(converter.validateString("b10"), true);
    ck_assert_int_eq(converter.validateString("b11"), true);
    ck_assert_int_eq(converter.validateString("b110"), true);
    ck_assert_int_eq(converter.validateString("b111"), true);
    ck_assert_int_eq(converter.validateString("b1110"), true);

    ck_assert_int_eq(converter.validateString("b1201"), false);
    ck_assert_int_eq(converter.validateString("b1234"), false);
    ck_assert_int_eq(converter.validateString("b12aef"), false);

#test octal_check
    Converter converter;
    ck_assert_int_eq(converter.validateString("o0"), true);
    ck_assert_int_eq(converter.validateString("o1"), true);
    ck_assert_int_eq(converter.validateString("o2"), true);
    ck_assert_int_eq(converter.validateString("o3"), true);
    ck_assert_int_eq(converter.validateString("o671"), true);
    ck_assert_int_eq(converter.validateString("o1234567"), true);
    ck_assert_int_eq(converter.validateString("o7654321"), true);

    ck_assert_int_eq(converter.validateString("o3478"), false);
    ck_assert_int_eq(converter.validateString("b88ee"), false);
    ck_assert_int_eq(converter.validateString("b1218"), false);

#test hex_check
    Converter converter;
    ck_assert_int_eq(converter.validateString("0x0"), true);
    ck_assert_int_eq(converter.validateString("0x1"), true);
    ck_assert_int_eq(converter.validateString("0xa"), true);
    ck_assert_int_eq(converter.validateString("0xb"), true);
    ck_assert_int_eq(converter.validateString("0xc"), true);
    ck_assert_int_eq(converter.validateString("0xd"), true);
    ck_assert_int_eq(converter.validateString("0xe"), true);
    ck_assert_int_eq(converter.validateString("0xf"), true);
    ck_assert_int_eq(converter.validateString("0x1234567890abcdef"), true);

    ck_assert_int_eq(converter.validateString("0xm0"), false);
    ck_assert_int_eq(converter.validateString("0xa?"), false);
    ck_assert_int_eq(converter.validateString("0aeg"), false);

#tcase Convert check
#test number1
    Converter converter("1");
    ck_assert_str_eq(converter.convertToBaseString(2).c_str(), "b1");
    ck_assert_str_eq(converter.convertToBaseString(8).c_str(), "o1");
    ck_assert_str_eq(converter.convertToBaseString(16).c_str(), "0x1");

#test number2
    Converter converter("2");
    ck_assert_str_eq(converter.convertToBaseString(2).c_str(), "b10");
    ck_assert_str_eq(converter.convertToBaseString(8).c_str(), "o2");
    ck_assert_str_eq(converter.convertToBaseString(16).c_str(), "0x2");

#test number10
    Converter converter("10");
    ck_assert_str_eq(converter.convertToBaseString(2).c_str(), "b1010");
    ck_assert_str_eq(converter.convertToBaseString(8).c_str(), "o12");
    ck_assert_str_eq(converter.convertToBaseString(16).c_str(), "0xa");

#test number16
    Converter converter("16");
    ck_assert_str_eq(converter.convertToBaseString(2).c_str(), "b10000");
    ck_assert_str_eq(converter.convertToBaseString(8).c_str(), "o20");
    ck_assert_str_eq(converter.convertToBaseString(16).c_str(), "0x10");

