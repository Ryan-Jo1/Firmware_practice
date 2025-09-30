#include <gpiod.h>
#include <unistd.h>
#include <stdio.h>
#include <signal.h>

struct gpiod_line *line;
struct gpiod_chip *chip;

void cleanup(int signum) {
    gpiod_line_set_value(line, 0); // LED off
    gpiod_line_release(line);
    gpiod_chip_close(chip);
    printf("\nLED turned off. Exiting.\n");
    _exit(0);
}

int main() {
    chip = gpiod_chip_open_by_name("gpiochip0");
    line = gpiod_chip_get_line(chip, 17);
    gpiod_line_request_output(line, "blink", 0);

    signal(SIGINT, cleanup); // handle Ctrl+C

    while (1) {
        gpiod_line_set_value(line, 1);
        sleep(1);
        gpiod_line_set_value(line, 0);
        sleep(1);
    }

    return 0;
}

