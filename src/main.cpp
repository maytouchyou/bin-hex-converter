#include <getopt.h>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <iostream>
#include <locale.h>
#include <libintl.h>
#include <libgen.h>
#include "converter.h"

#define _(STRING) gettext(STRING)
#define N_(STRING) (STRING)

const char *argp_program_version = "0.0.1";
const char *argp_program_bug_address = "<user@alt.com>";

char *bname = nullptr;

char doc[] = N_("Simple bin-hex converter");

typedef struct {
    int src_base;
    int dst_base;
    std::string number;
    bool help;
} arguments_t;


void print_help(const char* program_name) {
    std::cout << _("Usage: ") << program_name << _(" [OPTIONS]\n")
              << _("Options:\n")
              << _("  -f, --from   BASE   Source base (default: 10)\n")
              << _("  -t, --to     BASE   Destination base (default: 2)\n")
              << _("  -n, --number NUM    Number to convert\n")
              << _("  -h, --help          Show this help message\n");
}

bool parse_arguments(int argc, char *argv[], arguments_t &args)
{
    enum { OPT_FROM, OPT_TO, OPT_NUMBER };

    static struct option long_options[] = {
        {_("from"),   required_argument, nullptr, 'f'},
        {_("to"),     required_argument, nullptr, 't'},
        {_("number"), required_argument, nullptr, 'n'},
        {_("help"),   no_argument,       nullptr, 'h'},
        {nullptr,  0,                 nullptr,  0}
    };

    int opt;
    while ((opt = getopt_long(argc, argv, "f:t:n:h",
                              long_options, nullptr)) != -1) {
        switch (opt) {
            case 'f':
                args.src_base = atoi(optarg);
                if (args.src_base < 2 || args.src_base > 36) {
                    std::cerr << _("Error: --from must be 2..36\n");
                    return false;
                }
                break;
            case 't':
                args.dst_base = atoi(optarg);
                if (args.dst_base < 2 || args.dst_base > 36) {
                    std::cerr << _("Error: --to must be 2..36\n");
                    return false;
                }
                break;
            case 'n':
                args.number = std::string(optarg);
                break;
            case 'h':
                args.help = true;
                return true;
            default:
                return false;
        }
    }
    return true;
}

int main(int argc, char *argv[])
{
    setlocale(LC_ALL, "");
    bindtextdomain("bin-hex-converter", LOCALE_PATH);
    textdomain("bin-hex-converter");

    bname = basename(argv[0]);

    arguments_t args = {
        .src_base = 10,
        .dst_base = 2,
        .number   = "",
        .help     = false
    };

    if (!parse_arguments(argc, argv, args)){
        print_help(bname);
        return EXIT_FAILURE;
    }

    if (args.help){
        print_help(bname);
        return EXIT_SUCCESS;
    }

    if (args.number.empty()) {
        std::cerr << _("Error: --number is required\n");
        print_help(bname);
        return EXIT_FAILURE;
    }

    Converter converter(args.number);

    std::cout << _("Original value: ") << args.number << "\n";

    if (!converter.validateString(args.number)) {
        std::cerr << _("Input correct number\n");
        return EXIT_FAILURE;
    }

    converter.toInt();
    converter.printAllBases();
    //std::cout << "0aeg:" << converter.validateString("0xm0") << "\n";

    return EXIT_SUCCESS;
}
