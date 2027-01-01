#ifndef _DS34USB_H_
#define _DS34USB_H_

#include "irx.h"

#define SONY_VID            0x054C
#define DS34_VID            0x054C
#define DS3_PID             0x0268
#define DS4_PID             0x05C4
#define DS4_PID_SLIM        0x09CC
#define GUITAR_HERO_PS3_PID 0x0100
#define ROCK_BAND_PS3_PID   0x0200

#define DS3       0
#define DS4       1
#define GUITAR_GH 2
#define GUITAR_RB 3

#define MODEL_GUITAR 1
#define MODEL_PS2    3

#define MAX_BUFFER_SIZE 64

struct ds2report {
    u8 ButtonStateL;
    u8 ButtonStateH;
    u8 RightStickX;
    u8 RightStickY;
    u8 LeftStickX;
    u8 LeftStickY;
    u8 PressureRight;
    u8 PressureLeft;
    u8 PressureUp;
    u8 PressureDown;
    u8 PressureTriangle;
    u8 PressureCircle;
    u8 PressureCross;
    u8 PressureSquare;
    u8 PressureL1;
    u8 PressureR1;
    u8 PressureL2;
    u8 PressureR2;
} __attribute__((packed));

struct ds3report {
    u8 ButtonStateL;
    u8 ButtonStateH;
    u8 PSButton : 1;
    u8 : 7;
    u8 : 8;
    u8 LeftStickX;
    u8 LeftStickY;
    u8 RightStickX;
    u8 RightStickY;
    u8 : 8;
    u8 : 8;
    u8 : 8;
    u8 : 8;
    u8 PressureUp;
    u8 PressureRight;
    u8 PressureDown;
    u8 PressureLeft;
    u8 PressureL2;
    u8 PressureR2;
    u8 PressureL1;
    u8 PressureR1;
    u8 PressureTriangle;
    u8 PressureCircle;
    u8 PressureCross;
    u8 PressureSquare;
    u8 : 8;
    u8 : 8;
    u8 : 8;
    u8 Power;
    u8 Status;
    u8 : 8;
    u8 : 8;
    u8 : 8;
    u8 : 8;
    u8 : 8;
    u8 : 8;
    u8 : 8;
    u8 : 8;
    u8 : 8;
    u8 : 8;
} __attribute__((packed));

struct ds4report {
    u8 ReportID;
    u8 LeftStickX;
    u8 LeftStickY;
    u8 RightStickX;
    u8 RightStickY;
    u8 Dpad : 4;
    u8 Square : 1;
    u8 Cross : 1;
    u8 Circle : 1;
    u8 Triangle : 1;
    u8 L1 : 1;
    u8 R1 : 1;
    u8 L2 : 1;
    u8 R2 : 1;
    u8 Share : 1;
    u8 Options : 1;
    u8 L3 : 1;
    u8 R3 : 1;
    u8 PSButton : 1;
    u8 TPad : 1;
    u8 Counter : 6;
    u8 LeftTrigger;
    u8 RightTrigger;
    u16 Timestamp;
    u8 Battery;
    u8 : 8;
    u8 : 8;
    u8 : 8;
    u8 : 8;
    u8 : 8;
    u8 : 8;
    u8 : 8;
    u8 : 8;
    u8 : 8;
    u8 : 8;
    u8 : 8;
    u8 : 8;
    u8 : 8;
    u8 : 8;
    u8 : 8;
    u8 : 8;
    u8 Power : 4;
    u8 Usb_plugged : 1;
    u8 Headphones : 1;
    u8 Microphone : 1;
    u8 : 1;
} __attribute__((packed));

struct ds3guitarreport {
    u8 ButtonStateL;
    u8 ButtonStateH;
    u8 PSButton : 1;
    u8 : 7;
    u8 : 8;
    u8 LeftStickX;
    u8 LeftStickY;
    u8 RightStickX;
    u8 RightStickY;
} __attribute__((packed));

typedef struct _usb_ds34
{
    int devId;
    int sema;
    int cmd_sema;
    int controlEndp;
    int interruptEndp;
    int outEndp;
    u8 enabled;
    u8 status;
    u8 type;
    u8 oldled[4];
    u8 lrum;
    u8 rrum;
    u8 update_rum;
    union
    {
        struct ds2report ds2;
        u8 data[18];
    };
    u8 analog_btn;
    u8 btn_delay;
} ds34usb_device;

enum eDS34USBStatus {
    DS34USB_STATE_DISCONNECTED = 0x00,
    DS34USB_STATE_AUTHORIZED = 0x01,
    DS34USB_STATE_CONFIGURED = 0x02,
    DS34USB_STATE_CONNECTED = 0x04,
    DS34USB_STATE_RUNNING = 0x08,
};

enum eHID {
    HID_FLAG_STATUS_REPORTED = 0x01,
    HID_FLAG_BUTTONS_CHANGED = 0x02,
    HID_FLAG_EXTENSION = 0x04,
    HID_FLAG_COMMAND_SUCCESS = 0x08,

    HID_USB_GET_REPORT_FEATURE = 0x03,
    HID_USB_SET_REPORT_OUTPUT = 0x02,
    HID_USB_DATA_INPUT = 0x01,

    PS3_F4_REPORT_ID = 0xF4,
    PS3_F4_REPORT_LEN = 0x04,

    PS3_01_REPORT_ID = 0x01,
    PS3_01_REPORT_LEN = 0x30,

    PS4_02_REPORT_ID = 0x02,
    PS4_11_REPORT_ID = 0x11,
    PS4_11_REPORT_LEN = 0x4D,
};

int ds34usb_init(u8 pads, u8 options);
int ds34usb_get_status(int port);
int ds34usb_get_model(int port);
void ds34usb_reset();
int ds34usb_get_data(u8 *dst, int size, int port);
void ds34usb_set_rumble(u8 lrum, u8 rrum, int port);
void ds34usb_set_mode(int mode, int lock, int port);

#endif
