 
#include "pro_buff.h"
 
ProBuff::ProBuff(uint32_t n){
    if (n == 0) n = 32;
    if (n > BUFF_MAX_LEN) n = BUFF_MAX_LEN;
    len_ = n;
    base_ = new uint8_t[len_];
}

ProBuff::~ProBuff(){
    delete[] base_;
}

uint8_t* ProBuff::base() {return base_;}
const uint8_t* ProBuff::base() const {return base_;}

//-------------------------------------------------------------
uint32_t ProBuff::fill_get(){
    if (fill_ >= track_){
        return (fill_-track_);
    } else {
        return ((len_ - fill_) + track_);
    }
}

void ProBuff::clear(){
    *base_ = 0;
    fill_ = 0;
    track_ = 0;
}

//-------------------------------------------------------------
//data append with not overwrite on track pointer
bool ProBuff::add(uint8_t new_data){
	if (base_ > 0){
		base_[fill_] = new_data;
		fill_++;
		if (fill_ == len_) fill_ = 0;
		if (fill_ != track_) return true;
		else {
			if (fill_ > 0) fill_--;
			else fill_ = (len_ - 1);
			return false;
		}  
	}
	return false;
}

///data append and add "0" at the end. Not overwrite on track pointer
bool ProBuff::add(uint8_t* src){
	bool result;
	while (*src > 0){
		result = add((uint8_t)(*src));
		if (!result) break;
		src++;
	}
	base_[fill_] = 0;
	return result;
}

bool ProBuff::add(uint8_t* src, uint32_t len){
	bool result;
	while (len > 0){
		result = add((uint8_t)(*src));
		if (!result) break;
		src++; len--;
	}
	base_[fill_] = 0;
	return result;
}

//-------------------------------------------------------------
uint8_t ProBuff::data_get(uint32_t index){
	if (base_ > 0) return base_[index];
	else return 0;
}

//-------------------------------------------------------------
uint8_t ProBuff::data_get(){
	uint8_t data;
	if (track_ != fill_){
		data = data_get(track_);
		track_++;
		if (track_ == len_) track_ = 0;
		return data;
	}
	return 0;
}

bool ProBuff::data_check(){
	if (track_ != fill_) return true;
	return false;
}

//-------------------------------------------------------------
bool ProBuff::text_add(char new_char){
	return add((uint8_t)new_char);
}

bool ProBuff::text_add(char* src){
	return add((uint8_t*)src);
}

bool ProBuff::text_add(const char* src){
	return add((uint8_t*)src);
}

bool ProBuff::text_add(char* src, uint32_t maxlen){
	bool result;
	while (maxlen > 0){
		result = add((uint8_t)(*src));
		if (!result) break;
		src++;
		maxlen--;
	}
	base_[fill_] = 0;
	return result;
}

//-----------------------------------------------------------------------------------
uint32_t ProBuff::text_add(uint32_t val){
	uint8_t buff[32];
	int16_t i = 0;
	uint32_t result = 0;

	for (i = 0; i < 30; i++){
		buff[i] = (val % 10) + '0';
		val /= 10;
		result++;
		if (val == 0) break;
	}

	for (; i >= 0; i--){
		add(buff[i]);
	}
	base_[fill_] = 0;
	return result;
}

//-----------------------------------------------------------------------------------
uint32_t ProBuff::text_add(int32_t val){
	uint32_t result = 0;
	if (val < 0){
		val *= -1;
		add('-');
		result++;
	}
	result += text_add((uint32_t) val);
	return result;
}

//-----------------------------------------------------------------------------------
uint32_t ProBuff::text_add(int32_t val, uint32_t len){
	uint8_t buff[32];
	int16_t i = 0;
	uint32_t result = 0;

	if (val < 0){
		val *= -1;
		add('-');
		result++;
	}

	for (; i < 30; i++){
		buff[i] = (val % 10) + '0';
		val /= 10;
		result++;
		if (val == 0) break;
	}

	while (result < len){
		i++;
		buff[i] = ' ';
		result++;
	}
	if (result > len){
		i = (len - 1);
	}

	for (; i >= 0; i--){
		add(buff[i]);
	}
	base_[fill_] = 0;
	return result;
}

//-----------------------------------------------------------------------------------
bool ProBuff::hex_add(uint8_t val){
	uint8_t half;
	bool result;

	half = (val & 0xF0);
	half >>= 4;
	if (half <= 9) {
		result = add((uint8_t)(half + '0'));
	} else {
		result = add((uint8_t)(half - 10 + 'A'));
	}

	half = (val & 0x0F);
	if (half <= 9) {
		result = add((uint8_t)(half + '0'));
	} else {
		result = add((uint8_t)(half - 10 + 'A'));
	}
	return result;
}

//-----------------------------------------------------------------------------------
bool ProBuff::hex_add(uint32_t val){
	add('x');
	hex_add((uint8_t)((val>>24) & 0xFF));
	hex_add((uint8_t)((val>>16) & 0xFF));
	hex_add((uint8_t)((val>>8) & 0xFF));
	return hex_add((uint8_t)(val & 0xFF));
}

//-----------------------------------------------------------------------------------
uint32_t ProBuff::copyb2b(ProBuff* destbuff){
	uint8_t data;
	uint32_t i = 0;
	while (track_ != fill_){
		data = data_get();
		destbuff->add(data);
		i++;
	}
	return i;
}

//-----------------------------------------------------------------------------------
uint32_t ProBuff::copy_from_buff(ProBuff* srcbuff){
	uint8_t data;
	uint32_t i = 0;
	while (srcbuff->track_ != srcbuff->fill_){
		data = srcbuff->data_get();
		add(data);
	}
	return i;
}