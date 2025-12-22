    #include "ltr303.h"
    
    int file;

    int32_t init(int adapter_nr)
    {
        int file;
        char filename[20];

        sprintf(filename, "/dev/i2c-%d", adapter_nr);
        if((file = open(filename, O_RDWR)) < 0){
            //error handling
            exit(1);
        }  

        int addr = 0x29; //The i2c address
        if (ioctl(file,I2C_SLAVE,addr) < 0) {
            /* ERROR HANDLING; you can check errno to see what went wrong */
            exit(1);
        }
        return file;
    }

    int32_t set_active()
    {
        usleep(100 * 1000);

        __s32 res = write_byte(0x80, 0x01);

        usleep(10 * 1000);

        return res;
    }
    
    int32_t has_new_data()
    {
        __s32 res = read_byte(0x8c);
        if(res &(1 << 2))
            return 1;
        else
            return 0;
    }

    uint16_t sample_data_ch1()
    {   
        __s32 resLow;
        __s32 resHigh;

        resLow = read_byte(0x88);

        resHigh = read_byte(0x89);
        
        return uint8_x2_to_uint16(resLow, resHigh);
    }

    uint16_t sample_data_ch0()
    {    
        __s32 resLow;
        __s32 resHigh;

        resLow = read_byte(0x8a);

        resHigh = read_byte(0x8b);
        
        return uint8_x2_to_uint16(resLow, resHigh);
    }

    int32_t set_gain(uint8_t gain)
    {
       switch (gain)
       {
            case 0:
                write_byte(0x80, 0x01);
                break;
            case 1:
                write_byte(0x80, 0x05);
                break;
            case 2:
                write_byte(0x80, 0x09);
                break;
            case 3:
                write_byte(0x80, 0x0d);
                break;
            case 4:
                write_byte(0x80, 0x11);
                break;
            case 5:
                write_byte(0x80, 0x15);
                break;
            case 6:
                write_byte(0x80, 0x19);
                break;
            case 7:
                write_byte(0x80, 0x1d);
                break;

            default: 
       }
    }


    uint16_t uint8_x2_to_uint16(uint8_t byteLow, uint8_t byteHigh)
    {
        return ((uint16_t)byteHigh << 8 ) | (uint8_t)byteLow;
    }

    int8_t write_byte(__u8 reg, __s32 data)
    {
        return i2c_smbus_write_byte_data(file, reg, data);

    }

    int8_t read_byte(__u8 reg)
    {
        __s32 res = i2c_smbus_read_byte_data(file, reg);
        if (res < 0) {
            /* ERROR HANDLING: i2c transaction failed */
            return 0;
        } else {
            /* res contains the read word */
            return res;
        }
        
    }

    float conver_to_lux(uint16_t ch0, uint16_t ch1)
    {
        float als_lux, als_gain, als_int;  

        float ratio = (float)ch1/((float)ch0 + (float)ch1);

        als_gain = 1;
        als_int = 1;

        if(ratio < 0.45)
            als_lux = (1.7743 * ch0 + 1.1059 * ch1) / als_gain / als_int;
        else if(ratio < 0.64 && ratio >= 0.45)
            als_lux = (4.2785 * ch0 - 1.9548 * ch1) / als_gain / als_int;
        else if(ratio < 0.85 && ratio >= 0.64)
            als_lux = (0.5926 * ch0 + 0.1185 * ch1) / als_gain / als_int;
        else
            als_lux = 0;

        return als_lux;

    }