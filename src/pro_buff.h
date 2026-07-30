#ifndef _PROBUFF_H_
#define _PROBUFF_H_

#include "inttypes.h"

class ProBuff{
    private:
        uint8_t* base_;
        uint32_t len_;
        volatile uint32_t fill_;
        volatile uint32_t track_;

    public:
        static const int BUFF_MAX_LEN = (8*1024);
        
        ProBuff(uint32_t n);
        ~ProBuff();
        uint8_t* base();
        const uint8_t* base() const;
        uint32_t fill_get();
        void clear();
        bool add(uint8_t new_data);
        bool add(uint8_t* src);
        bool add(uint8_t* src, uint32_t len);

        uint8_t data_get(uint32_t index);
        uint8_t data_get();
        bool data_check();

        bool text_add(char new_char);
        bool text_add(char* src);
        bool text_add(const char* src);
        bool text_add(char* src, uint32_t maxlen);
        uint32_t text_add(uint32_t val);
        uint32_t text_add(int32_t val);
        uint32_t text_add(int32_t val, uint32_t len);
        
        bool hex_add(uint8_t val);
        bool hex_add(uint32_t val);

        uint32_t copyb2b(ProBuff* destbuff);
        uint32_t copy_from_buff(ProBuff* srcbuff);
};
#endif

