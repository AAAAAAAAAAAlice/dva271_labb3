#ifndef ltr303
#define ltr303

    #include <stdint.h>
    #include <stdio.h>
    #include <linux/i2c-dev.h>
    #include <linux/i2c.h>
    #include <fcntl.h>
    #include <sys/ioctl.h>
    #include <i2c/smbus.h>
    #include <unistd.h>

    extern int file;

    int32_t init(int adapter_nr);

    int32_t set_active();
    
    int32_t has_new_data();
    
    uint16_t sample_data_ch1();
    
    uint16_t sample_data_ch0();

    int32_t set_gain(uint8_t gain);

    uint16_t uint8_x2_to_uint16(uint8_t byteLow, uint8_t byteHigh);
    
    int8_t write_byte(__u8 reg, __s32 data);

    int8_t read_byte(__u8 reg);

    float conver_to_lux(uint16_t ch0, uint16_t ch1);


#endif