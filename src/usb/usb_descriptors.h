/**
 * @file usb_descriptors.h
 * @brief USB Descriptors and Endpoint Definitions Header
 */

#ifndef USB_DESCRIPTORS_H_
#define USB_DESCRIPTORS_H_

#include <stdint.h>
#include "tusb.h"
#include "../../board_config.h"

#ifdef __cplusplus
extern "C" {
#endif

enum {
    ITF_NUM_HID = 0,
    ITF_NUM_TOTAL
};

#define EPNUM_HID   0x81

#ifdef __cplusplus
}
#endif

#endif /* USB_DESCRIPTORS_H_ */
