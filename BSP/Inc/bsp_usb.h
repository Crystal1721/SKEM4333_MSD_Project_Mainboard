#ifndef BSP_USB_H_
#define BSP_USB_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

void   bsp_usb_init(void);
void   bsp_usb_rx_isr(const uint8_t *data, uint32_t len);
size_t bsp_usb_read(uint8_t *buf, size_t size, uint32_t timeout_ms);
bool   bsp_usb_write(const uint8_t *data, size_t len);    


#endif // BSP_USB_H_