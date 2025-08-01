#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <linux/input.h>
#include <unistd.h>
#include "../include/keymap.h"

#define DEVICE "/dev/input/event3"  // Cambia esto según tu teclado

int main() {
    struct input_event ev;
    int fd = open(DEVICE, O_RDONLY);
    if (fd == -1) {
        perror("No se pudo abrir el dispositivo de entrada");
        exit(EXIT_FAILURE);
    }

    printf("⏺️  Escuchando pulsaciones en %s...\n", DEVICE);
    while (read(fd, &ev, sizeof(struct input_event))) {
        if (ev.type == EV_KEY && ev.value == 1) { // Solo pulsaciones (no soltado)
            if (ev.code < KEY_MAX)
                printf("🡺 Tecla: %s\n", keymap[ev.code]);
        }
    }

    close(fd);
    return 0;
}
