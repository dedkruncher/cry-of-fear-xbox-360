/*
 * Cry of Fear Xbox 360 port — console bring-up probe.
 *
 * This is a standalone hardware diagnostic, not the game or an engine port.
 * It uses the public libXenon API and is built as a PowerPC ELF for XeLL.
 */

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include <console/console.h>
#include <input/input.h>
#include <usb/usbmain.h>
#include <xenon_soc/xenon_power.h>
#include <xenos/xenos.h>

int main(void)
{
    struct controller_data_s pad;

    xenos_init(VIDEO_MODE_AUTO);
    console_init();
    xenon_make_it_faster(XENON_SPEED_FULL);

    usb_init();
    usb_do_poll();

    console_clrscr();
    printf("Cry of Fear - Xbox 360 bring-up\n");
    printf("--------------------------------\n");
    printf("libXenon diagnostic build\n");
    printf("Video initialization: requested\n");
    printf("USB controller polling: active\n");
    printf("\n");
    printf("Press Guide or Y to exit via XeLL.\n");

    while (true)
    {
        usb_do_poll();

        if (get_controller_data(&pad, 0) && (pad.logo || pad.y))
            exit(0);
    }

    return 0;
}
