/*
 * Linux input event reader.
 *
 * Reads raw events from an evdev device (/dev/input/eventX) and prints
 * key presses in real time. Built to learn how the Linux input subsystem
 * delivers keyboard events to user space.
 *
 * Usage:
 *   input_reader --list            list input devices and their names
 *   input_reader /dev/input/eventX print key presses from that device
 *
 * Reading /dev/input requires root or membership in the "input" group.
 * Only run it on machines you own or have permission to use.
 */
#define _DEFAULT_SOURCE
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <linux/input.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

#include "keymap.h"

static volatile sig_atomic_t running = 1;

static void on_signal(int sig) { (void)sig; running = 0; }

static void usage(const char *prog) {
    fprintf(stderr,
            "usage: %s --list\n"
            "       %s /dev/input/eventX\n", prog, prog);
}

static int list_devices(void) {
    DIR *dir = opendir("/dev/input");
    if (!dir) { perror("/dev/input"); return EXIT_FAILURE; }

    struct dirent *de;
    while ((de = readdir(dir)) != NULL) {
        if (strncmp(de->d_name, "event", 5) != 0) continue;

        char path[300];
        snprintf(path, sizeof(path), "/dev/input/%s", de->d_name);

        char name[256] = "(permission denied)";
        int fd = open(path, O_RDONLY);
        if (fd >= 0) {
            if (ioctl(fd, EVIOCGNAME(sizeof(name)), name) < 0)
                strcpy(name, "(unknown)");
            close(fd);
        }
        printf("%-20s %s\n", path, name);
    }
    closedir(dir);
    return EXIT_SUCCESS;
}

static int read_events(const char *device) {
    int fd = open(device, O_RDONLY);
    if (fd < 0) {
        fprintf(stderr, "cannot open %s: %s\n", device, strerror(errno));
        if (errno == EACCES)
            fprintf(stderr, "hint: run with sudo or add your user to the 'input' group\n");
        return EXIT_FAILURE;
    }

    char name[256] = "unknown device";
    ioctl(fd, EVIOCGNAME(sizeof(name)), name);
    printf("Listening on %s (%s). Press Ctrl+C to stop.\n", device, name);
    fflush(stdout);

    struct input_event ev;
    while (running) {
        ssize_t n = read(fd, &ev, sizeof(ev));
        if (n < 0) {
            if (errno == EINTR) continue;           /* interrupted by a signal */
            perror("read");
            close(fd);
            return EXIT_FAILURE;
        }
        if (n != (ssize_t)sizeof(ev)) {
            fprintf(stderr, "short read (%zd bytes), stopping\n", n);
            break;
        }

        /* value: 0 = release, 1 = press, 2 = autorepeat. Show presses only. */
        if (ev.type == EV_KEY && ev.value == 1) {
            const char *k = key_name(ev.code);
            if (k) printf("key: %s\n", k);
            else   printf("key: code %u\n", ev.code);
            fflush(stdout);
        }
    }

    close(fd);
    return EXIT_SUCCESS;
}

int main(int argc, char **argv) {
    if (argc != 2) { usage(argv[0]); return EXIT_FAILURE; }

    struct sigaction sa = { .sa_handler = on_signal };  /* no SA_RESTART: read() returns EINTR */
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);

    if (strcmp(argv[1], "--list") == 0) return list_devices();
    if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0) {
        usage(argv[0]);
        return EXIT_SUCCESS;
    }
    return read_events(argv[1]);
}
