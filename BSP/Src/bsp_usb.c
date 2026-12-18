#include "bsp_usb.h"

#include <string.h>

#include "FreeRTOS.h"
#include "stream_buffer.h"
#include "task.h" 

#include "usbd_cdc_if.h"

extern USBD_HandleTypeDef hUsbDeviceFS;

extern uint8_t UserRxBufferFS[APP_RX_DATA_SIZE];
extern uint8_t UserTxBufferFS[APP_TX_DATA_SIZE];

static StreamBufferHandle_t usb_rx_stream = NULL;

void bsp_usb_init(void)
{
    usb_rx_stream = xStreamBufferCreate(APP_RX_DATA_SIZE, 1);
    configASSERT(usb_rx_stream != NULL);
}

void bsp_usb_rx_isr(const uint8_t *data, uint32_t len)
{
    BaseType_t woken = pdFALSE;

    if (usb_rx_stream != NULL)
        xStreamBufferSendFromISR(usb_rx_stream, data, len, &woken);

    portYIELD_FROM_ISR(woken);
}

size_t bsp_usb_read(uint8_t *buf, size_t size, uint32_t timeout_ms)
{
    return xStreamBufferReceive(usb_rx_stream, buf, size, pdMS_TO_TICKS(timeout_ms));
}

bool bsp_usb_write(const uint8_t *data, size_t len)
{
    if (len == 0 || len > sizeof(UserTxBufferFS))
        return false;
    if (hUsbDeviceFS.dev_state != USBD_STATE_CONFIGURED)
        return false;                             // Not connect yet

    USBD_CDC_HandleTypeDef *cdc = hUsbDeviceFS.pClassData;
    if (cdc == NULL || cdc->TxState != 0)
        return false;                               

    memcpy(UserTxBufferFS, data, len);
    return CDC_Transmit_FS(UserTxBufferFS, (uint16_t)len) == USBD_OK;
}