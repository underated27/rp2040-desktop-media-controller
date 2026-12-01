/**
 * @file usb_descriptors.c
 * @brief USB Device, Configuration, and HID Report Descriptors
 */

#include "tusb.h"
#include "usb_descriptors.h"
#include "../../board_config.h"

/* ========================================================================== */
/*                           Device Descriptor                                */
/* ========================================================================== */

static const tusb_desc_device_t desc_device = {
    .bLength            = sizeof(tusb_desc_device_t),
    .bDescriptorType    = TUSB_DESC_DEVICE,
    .bcdUSB             = 0x0200,

    .bDeviceClass       = 0x00,
    .bDeviceSubClass    = 0x00,
    .bDeviceProtocol    = 0x00,
    .bMaxPacketSize0    = CFG_TUD_ENDPOINT0_SIZE,

    .idVendor           = USB_DEV_VID,
    .idProduct          = USB_DEV_PID,
    .bcdDevice          = USB_DEV_BCD,

    .iManufacturer      = 0x01,
    .iProduct           = 0x02,
    .iSerialNumber      = 0x03,

    .bNumConfigurations = 0x01
};

uint8_t const * tud_descriptor_device_cb(void) {
    return (uint8_t const *) &desc_device;
}

/* ========================================================================== */
/*                         HID Report Descriptor                              */
/* ========================================================================== */

/**
 * Combined HID Report Descriptor:
 * - Report ID 1: Standard 8-byte Keyboard (with modifiers and 6 keycodes)
 * - Report ID 2: 16-bit Consumer Control (usages 0x0000 - 0x03FF)
 */
static const uint8_t desc_hid_report[] = {
    TUD_HID_REPORT_DESC_KEYBOARD( HID_REPORT_ID(REPORT_ID_KEYBOARD) ),
    TUD_HID_REPORT_DESC_CONSUMER( HID_REPORT_ID(REPORT_ID_CONSUMER_CONTROL) )
};

uint8_t const * tud_hid_descriptor_report_cb(uint8_t itf) {
    (void) itf;
    return desc_hid_report;
}

/* ========================================================================== */
/*                      Configuration Descriptor                              */
/* ========================================================================== */

#define CONFIG_TOTAL_LEN  (TUD_CONFIG_DESC_LEN + TUD_HID_DESC_LEN)

static const uint8_t desc_configuration[] = {
    /* Config number, interface count, string index, total length, attribute, power in mA */
    TUD_CONFIG_DESCRIPTOR(1, ITF_NUM_TOTAL, 0, CONFIG_TOTAL_LEN, TUSB_DESC_CONFIG_ATT_REMOTE_WAKEUP, 100),

    /* Interface number, string index, protocol, report descriptor len, EP In & size, polling interval */
    TUD_HID_DESCRIPTOR(ITF_NUM_HID, 0, HID_ITF_PROTOCOL_NONE, sizeof(desc_hid_report), EPNUM_HID, CFG_TUD_HID_EP_BUFSIZE, 5)
};

uint8_t const * tud_descriptor_configuration_cb(uint8_t index) {
    (void) index;
    return desc_configuration;
}

/* ========================================================================== */
/*                         String Descriptors                                 */
/* ========================================================================== */

static char const* string_desc_arr[] = {
    (const char[]) { 0x09, 0x04 },               /* 0: Supported language: English (0x0409) */
    "RP2040 Embedded Systems Lab",               /* 1: Manufacturer */
    "Dual-Mode Media & Macro Controller",        /* 2: Product */
    "RP2040-MEDIA-001",                          /* 3: Serial Number */
};

static uint16_t _desc_str[32];

uint16_t const* tud_descriptor_string_cb(uint8_t index, uint16_t langid) {
    (void) langid;
    uint8_t chr_count;

    if (index == 0) {
        memcpy(&_desc_str[1], string_desc_arr[0], 2);
        chr_count = 1;
    } else {
        if (!(index < sizeof(string_desc_arr) / sizeof(string_desc_arr[0]))) {
            return NULL;
        }

        const char* str = string_desc_arr[index];
        chr_count = (uint8_t) strlen(str);
        if (chr_count > 31) {
            chr_count = 31;
        }

        /* Convert ASCII string into UTF-16LE */
        for (uint8_t i = 0; i < chr_count; i++) {
            _desc_str[1 + i] = (uint16_t) str[i];
        }
    }

    /* First byte is length (including header), second byte is descriptor type */
    _desc_str[0] = (uint16_t) ((TUSB_DESC_STRING << 8) | (2 * chr_count + 2));

    return _desc_str;
}
