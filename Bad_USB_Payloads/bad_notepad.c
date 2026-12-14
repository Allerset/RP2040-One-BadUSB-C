#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#include"bsp/board_api.h"
#include"tusb.h"
#include"usb_descriptors.h"

void usb_wait(uint32_t ms)
{
    uint32_t start = board_millis();
    while(board_millis() - start < ms)
    {
        tud_task();
    }
}

void send_key(uint8_t modifier, uint8_t keycode)
{
    uint8_t keycode_array[6] = {0};
    keycode_array[0] = keycode;

    tud_hid_keyboard_report(REPORT_ID_KEYBOARD, modifier, keycode_array);
    usb_wait(8);

    tud_hid_keyboard_report(REPORT_ID_KEYBOARD, 0, NULL);
    usb_wait(8);
        // Eger Shift/Ctrl gibi ozel bir tus kullanildiysa birakma suresini biraz uzun tut
    if (modifier != 0) {
        usb_wait(20);
    } else {
        usb_wait(8);
    }
}

// Uzun metinleri otomatik tuslara ceviren fonksiyon
void type_string(const char *str)
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        char ch = str[i];

        if (ch >= 'a' && ch <= 'z') 
        {
            if (ch == 'i') send_key(0, HID_KEY_APOSTROPHE); // Turkce Q'da kucuk noktalı 'i'
            else send_key(0, HID_KEY_A + (ch - 'a'));   
        }
        else if (ch >= 'A' && ch <= 'Z') 
        {
            if (ch == 'I') send_key(KEYBOARD_MODIFIER_LEFTSHIFT, HID_KEY_I); // Turkce Q'da buyuk noktasiz 'I'
            else send_key(KEYBOARD_MODIFIER_LEFTSHIFT, HID_KEY_A + (ch - 'A'));
        }
        else if (ch >= '1' && ch <= '9') send_key(0, HID_KEY_1 + (ch - '1'));
        else if (ch == '%') send_key(KEYBOARD_MODIFIER_LEFTSHIFT, HID_KEY_5);
        else if (ch == '\\') send_key(KEYBOARD_MODIFIER_RIGHTALT, HID_KEY_MINUS); // Turkce Q'da ters egik cizgi (\)
        else if (ch == '0')              send_key(0, HID_KEY_0);
        else if (ch == ' ')              send_key(0, HID_KEY_SPACE);
        else if (ch == '\n')             send_key(0, HID_KEY_ENTER);
        else if (ch == '.')              send_key(0, HID_KEY_SLASH); // Turkce Q'da nokta
        else if (ch == '\\')             send_key(KEYBOARD_MODIFIER_RIGHTALT, HID_KEY_MINUS); // Turkce Q'da ters egik cizgi (\)
        else if (ch == ',')              send_key(0, HID_KEY_GRAVE); // Turkce Q'da virgul
        else if (ch == ':')              send_key(KEYBOARD_MODIFIER_LEFTSHIFT, HID_KEY_SLASH); // Turkce Q'da iki nokta
        else if (ch == '/')              send_key(KEYBOARD_MODIFIER_LEFTSHIFT, HID_KEY_7);     // Turkce Q'da egik cizgi
        else if (ch == '_')              send_key(KEYBOARD_MODIFIER_LEFTSHIFT, HID_KEY_MINUS); // Alt tire
    }
}

void run_payload(void)
{
    send_key(KEYBOARD_MODIFIER_LEFTGUI,HID_KEY_R);
    usb_wait(500);
    type_string("%userprofile%\\videos\\hiworld.mp4\n");
    usb_wait(3000);

    send_key(KEYBOARD_MODIFIER_LEFTGUI,HID_KEY_R);
    usb_wait(500);
    type_string("notepad\n");
    usb_wait(700);

    type_string("bu bir deneme yazimidir\n");
    type_string("NE YAZACAGIMI BILMIYORUM SELAM BU ARADA\n");

}
int main(void)
{
    board_init();
    tusb_init();
    
    bool payload_executed = false;
    uint32_t start_time =board_millis();

    while(1)
    {
        tud_task();

        if(tud_mounted())
        {
            if(!payload_executed && (board_millis() - start_time > 1000))
            {
                run_payload();
                payload_executed = true;
            }
        }
        else
        {
            start_time = board_millis();
        }
    }
    return 0;
}
uint16_t tud_hid_get_report_cb(uint8_t instance, uint8_t report_id, hid_report_type_t report_type, uint8_t* buffer, uint16_t reqlen)
{
    (void) instance; (void) report_id; (void) report_type; (void) buffer; (void) reqlen;
    return 0;
}

void tud_hid_set_report_cb(uint8_t instance, uint8_t report_id, hid_report_type_t report_type, uint8_t const* buffer, uint16_t bufsize)
{
    (void) instance; (void) report_id; (void) report_type; (void) buffer; (void) bufsize;
}