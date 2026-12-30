/*
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Copyright (c) 2026 q66 <q66@chimera-linux.org>
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */

#include "config.h"

#include <cstdio>
#include <cstdlib>

#include <err.h>
#include <unistd.h>
#include <getopt.h>
#include <sys/utsname.h>

enum {
    ARG_UNKNOWN = 127,
    ARG_HELP,
    ARG_VERSION,
};

extern char const *__progname;

static void usage(bool help) {
    std::fprintf(
        help ? stdout : stderr,
        "Usage: %s [OPTION]...\n"
        "Display system information\n"
        "\n"
        "  -a, --all                behave as if `-snrvm` was specified\n"
        "  -s, --kernel-name        print the operating system kernel name\n"
        "  -n, --nodename           print the operating system hostname\n"
        "  -r, --kernel-release     print the kernel release\n"
        "  -v, --kernel-version     print the kernel version\n"
        "  -m, --machine            print the machine architecture name\n"
        "  -p, --processor          print the processor type (non-portable)\n"
        "  -i, --hardware-platform  print the hardware platform (non-portable)\n"
        "  -o, --operating-system   print the operating system\n"
        "      --help               print this help message\n"
        "      --version            print the version\n",
        __progname
    );
}

static void print_flag(char const *val, char arg, bool print, bool &space) {
    if (!print) {
        return;
    }
    char ubuf[16];
    std::snprintf(ubuf, sizeof(ubuf), "UNAME_%c", arg);
    char const *env = std::getenv(ubuf);
    std::printf("%s%s", space ? " " : "", env ? env : val);
    space = true;
}

int main(int argc, char **argv) {
    struct option lopts[] = {
        {"all", no_argument, 0, 'a'},
        {"kernel-name", no_argument, 0, 's'},
        {"nodename", no_argument, 0, 'n'},
        {"kernel-release", no_argument, 0, 'r'},
        {"kernel-version", no_argument, 0, 'v'},
        {"machine", no_argument, 0, 'm'},
        {"processor", no_argument, 0, 'p'},
        {"hardware-platform", no_argument, 0, 'i'},
        {"operating-system", no_argument, 0, 'o'},
        {"help", no_argument, 0, ARG_HELP},
        {"version", no_argument, 0, ARG_VERSION},
        {nullptr, 0, 0, 0},
    };

    bool kernel_name = false, nodename = false, kernel_release = false, \
         kernel_version = false, machine = false, processor = false, \
         hardware_platform = false, operating_system = false;

    for (;;) {
        auto c = getopt_long(argc, argv, "asnrvmpio", lopts, nullptr);
        if (c < 0) {
            break;
        }
        switch (c) {
            case 'a':
                kernel_name = nodename = kernel_release = kernel_version = machine = true;
                break;
            case 's':
                kernel_name = true;
                break;
            case 'n':
                nodename = true;
                break;
            case 'r':
                kernel_release = true;
                break;
            case 'v':
                kernel_version = true;
                break;
            case 'm':
                machine = true;
                break;
            case 'p':
                processor = true;
                break;
            case 'i':
                hardware_platform = true;
                break;
            case 'o':
                operating_system = true;
                break;
            case ARG_HELP:
                usage(true);
                return 0;
            case ARG_VERSION:
                std::printf("uname (" PROJECT_NAME ") " PROJECT_VERSION "\n");
                return 0;
            default:
                usage(false);
                return 1;
        }
    }

    if (argc <= 1) {
        kernel_name = true;
    }

    if (optind < argc) {
        usage(false);
        return 1;
    }

    struct utsname u;

    if (uname(&u) != 0) {
        err(1, "uname");
    }

    bool space = false;
    print_flag(u.sysname, 's', kernel_name || operating_system, space);
    print_flag(u.nodename, 'n', nodename, space);
    print_flag(u.release, 'r', kernel_release, space);
    print_flag(u.version, 'v', kernel_version, space);
    print_flag(u.machine, 'm', machine, space);
    print_flag("unknown", 'p', processor, space);
    print_flag("unknown", 'i', hardware_platform, space);

    if (space) {
        std::printf("\n");
    }

    return 0;
}
