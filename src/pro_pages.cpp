
#include "pro_pages.h"
#include "pro_txt_tools.h"


Pages::Pages(){
    pagebuff_ = new ProBuff(PAGE_BUFF_LEN);
    tempbuff_ = new ProBuff(PAGE_TBUFF_LEN);
}

Pages::~Pages(){
    delete[] pagebuff_;
}

bool Pages::begin(){
    pagebuff_->clear();
    tempbuff_->clear();
    css_len = TxtTools::txt_len_get((char*)CSS_STYLE_SHEET);
    return true;
}

//-----------------------------------------------------------------
bool Pages::add(uint8_t* src){
    return pagebuff_->add(src);
}
bool Pages::add(const uint8_t* src){
    return pagebuff_->add((uint8_t*)src);
}
bool Pages::add(uint8_t* src, uint32_t len){
    return pagebuff_->add(src, len);
}
bool Pages::add(char* src){
    return pagebuff_->text_add((char*)src);
}
bool Pages::add(const char* src){
    return pagebuff_->text_add((char*)src);
}
bool Pages::add(uint32_t val){
    return pagebuff_->text_add(val);
}
bool Pages::add(const char* src, uint32_t maxlen){
    return pagebuff_->text_add((char*)src, maxlen);
}

//-----------------------------------------------------------------
void Pages::clear(){
    pagebuff_->clear();
}
uint8_t* Pages::buff(){
    return pagebuff_->base();
}
uint32_t Pages::len(){
    return pagebuff_->fill_get();
}

char* Pages::ip4(uint8_t* src){
    tempbuff_->clear();
    TxtTools::bytes2valtxt(tempbuff_, src, 4, '.');
    return (char*)tempbuff_->base();
}


char* Pages::addrtc(uint8_t* rtcval){
    uint32_t v = *rtcval; rtcval++;
    v += (*rtcval) << 8; rtcval++;
    v += (*rtcval) << 16; rtcval++;
    v += (*rtcval) << 24;
    return addrtc(v);
}

char* Pages::addrtc(uint32_t rtcval){
    uint32_t v;
    tempbuff_->clear();
    v = ((rtcval>>24) & 0xFF);      //daymask
    if (v == 0) tempbuff_->text_add("OFF");
    else if (v == 1) tempbuff_->text_add("MO");
    else if (v == 2) tempbuff_->text_add("TU");
    else if (v == 4) tempbuff_->text_add("WE");
    else if (v == 8) tempbuff_->text_add("TH");
    else if (v == 16) tempbuff_->text_add("FR");
    else if (v == 32) tempbuff_->text_add("SA");
    else if (v == 64) tempbuff_->text_add("SU");
    else {
        tempbuff_->text_add("[");
        for(uint32_t i = 0; i<7; i++){
            if (v & (1<<i) == 0) tempbuff_->text_add("0");
            else tempbuff_->text_add("1");
        }
        tempbuff_->text_add("]");
    }

    tempbuff_->text_add(":");
    v = ((rtcval>>16) & 0xFF);      //hours
    tempbuff_->text_add(v);

    tempbuff_->text_add(":");
    v = ((rtcval>>8) & 0xFF);      //min
    tempbuff_->text_add(v);

    tempbuff_->text_add(":");
    v = ((rtcval>>0) & 0xFF);      //sec
    tempbuff_->text_add(v);

    return (char*)tempbuff_->base();
}

void Pages::label(const char* text){
    label((char*)text);
}

void Pages::label(char* text){
	add("<br><label>"); add(text); 
    add("</label><br>\r\n");
}

void Pages::hiden_input(const char* name, const char* val){
     add("<input type=\"hidden\" id=\""); add(name);
     add("\" name=\""); add(name); 
     add("\" value=\""); add(val); add("\">");
}

void Pages::link_button(const char* url, const char* text){
    add("<a href="); add(url); add("><button>"); 
    add(text); add("</button></a>\r\n");
}

void Pages::onclick_button(const char* func, const char* text){
    add("<button type=\"button\" onclick=\""); add(func);
    add("\">"); add(text); add("</button>\r\n");
}

void Pages::submit_button(const char* text){
    add("<input type =\"submit\" value =\""); 
    add(text); add("\">\r\n");
}

void Pages::hyperlink(const char* url, const char* text){
    add("<a href=\""); add(url); add("\">");
    add(text); add("</a>\r\n"); 
}

void Pages::imglink(const char* url, const char* img_url){
    add("<a href=\""); add(url); add("\"><img align=\"center\" src=\"");
    add(img_url); add("\"></a>\r\n"); 
}

void Pages::form_open(const char* url, const char* method){
    add("<form action=\""); add(url);
    add("\" method=\""); add(method); 
    add("\" id=\"myForm\""); add(">\r\n"); 
}

void Pages::form_close(){
    add("</form>\r\n"); 
}

void Pages::input_label(const char* id, const char* label, char* value){
    add("<label for=\""); add(id);
    add("\">"); add(label); add("</label>\r\n");
    add("<br><input type=\"text\" maxlength=\""); add(HTML_INPUT_MAX_LEN);
    add("\" id=\""); add(id);
    add("\" name=\""); add(id);
    add("\" value=\""); add(value); add("\">\r\n");
}

void Pages::input_label_list(const char* id, const char* label, const char* list, char* value){
    add("<label for=\""); add(id);
    add("\">"); add(label); add("</label>\r\n");
    add("<br><input type=\"text\" maxlength=\""); add(HTML_INPUT_MAX_LEN);
    add("\" list=\""); add(list);
    add("\" id=\""); add(id);
    add("\" name=\""); add(id);
    add("\" value=\""); add(value); add("\">\r\n");
}

void Pages::ena_dis(const char* id, const char* label, uint8_t val){
	add("<label for=\""); add(id);
    add("\">"); add(label); 
    add("</label>\r\n");
	add("<br><select name=\""); add(id); add("\" id=\""); add(id); add("\">\r\n");
    if (val == 0){
	    add("<option value=\"0\" hidden>DISABLE</option>\r\n"); 
    } else {
	    add("<option value=\"1\" hidden>ENABLE</option>\r\n"); 
    }
	add("<option value=\"0\">DISABLE</option>\r\n");
	add("<option value=\"1\">ENABLE</option>\r\n");
	add("</select>\r\n");
}


//-----------------------------------------------------------------
const char* Pages::css(uint32_t* len){
    *len = css_len;
    return CSS_STYLE_SHEET;
}

const uint8_t* Pages::favicon(uint32_t* len){
    *len = favicon_ico_size;
    return favicon_ico;
}

const uint8_t* Pages::logo(uint32_t* len){
    *len = logo_size;
    return logo_img;
}

//-----------------------------------------------------------------
//void Pages::pro_sett(Sett* src){
//    extsett_ = src;
//}

//-----------------------------------------------------------------
void Pages::head(){
	add(HTML_HEAD);
	add(HTML_BODY_OPEN);
        add(HTML_BODY_TOPDIV);
            imglink(PAGES_MAIN_URL, "logo.jpg");
        add(HTML_DIV_CLOSE);
}

void Pages::home(){
    clear();
	head();
	add(HTML_BODY_CONTDIV);
	add(HTML_BODY_GRIDDIV);
		add(HTML_BODY_CARDDIV);
        	link_button(PAGES_INOUT_URL, "IN/OUT");
			add(HTML_BR);
			link_button(PAGES_DEVSETT_URL, "DEVICE");
			add(HTML_BR);
			link_button(PAGES_WIFI_URL, "Wi-Fi");
			add(HTML_BR);
			link_button(PAGES_COMSETT_URL, "RS485");
			//add(HTML_BR);
			//link_button(PAGES_RTC_URL, "RTC");
			//add(HTML_BR);
			//link_button(PAGES_LOGOUT_URL, "LOGOUT");
		add(HTML_DIV_CLOSE);

		add(HTML_BODY_CARDDIV);
			info();
		add(HTML_DIV_CLOSE);

	add(HTML_DIV_CLOSE);
	add(HTML_DIV_CLOSE);


add(HTML_HB_CLOSE);
}

void Pages::inout(uint32_t *inputs){
    clear();
	head();
	add(HTML_BODY_CONTDIV);
	add(HTML_BODY_GRIDDIV);
        add(HTML_BODY_CARDDIV);
            form_open(PAGES_INOUT_URL, HTML_POST);
                label("Analog in (common with Outputs): ");
                add(*inputs); add("; "); inputs++;
                add(*inputs); add("; "); inputs++;
                inputs++;
                inputs++;
                add(HTML_BR);
                submit_button("Refresh");
            //form_close();
            //form_open(PAGES_INOUT_URL, HTML_POST);
                hiden_input("ioline", "");

                add(HTML_BR);
                if (*inputs == 0)
                    label("Wyjście 1 = OFF");
                else label("Wyjście 1 = ON");
                onclick_button("ioFunc('io1ON')", "OUT 1 ON");
                onclick_button("ioFunc('io1OFF')", "OUT 1 OFF");
                
                inputs++;
                if (*inputs == 0)
                    label("Wyjście 2 = OFF");
                else label("Wyjście 2 = ON");
                onclick_button("ioFunc('io2ON')", "OUT 2 ON");
                onclick_button("ioFunc('io2OFF')", "OUT 2 OFF");

                inputs++;
                if (*inputs == 0)
                    label("Wyjście 3 = OFF");
                else label("Wyjście 3 = ON");
                onclick_button("ioFunc('io3ON')", "OUT 3 ON");
                onclick_button("ioFunc('io3OFF')", "OUT 3 OFF");
                
                inputs++;
                if (*inputs == 0)
                    label("Wyjście 4 = OFF");
                else label("Wyjście 4 = ON");
                onclick_button("ioFunc('io4ON')", "OUT 4 ON");
                onclick_button("ioFunc('io4OFF')", "OUT 4 OFF");
                
                //add(HTML_BR);
            form_close();
            add(HTML_BR);
            link_button(PAGES_MAIN_URL, "BACK");
		add(HTML_DIV_CLOSE);         
	add(HTML_DIV_CLOSE);
	add(HTML_DIV_CLOSE);
    addIoScript();
add(HTML_HB_CLOSE);
}

void Pages::devset(){
    clear();
	head();
	add(HTML_BODY_CONTDIV);
	add(HTML_BODY_GRIDDIV);
        add(HTML_BODY_CARDDIV);
            form_open(PAGES_DEVSETT_URL, HTML_POST);
                ena_dis("apena", "Acces Point Mode", extsett->apEN);
                add(HTML_BR);
                input_label("apssid", "AP SSID", extsett->ap_ssid);
                add(HTML_BR);
                input_label("appass", "AP Password", extsett->ap_pass);
                add(HTML_BR);
                input_label("apip", "AP IP", ip4(extsett->apIP));
                add(HTML_BR);
                submit_button("Apply");
                add(HTML_DO_RECON);
            form_close();
            add(HTML_BR);
            link_button(PAGES_MAIN_URL, "BACK");
		add(HTML_DIV_CLOSE);         
	add(HTML_DIV_CLOSE);
	add(HTML_DIV_CLOSE);
add(HTML_HB_CLOSE);
}

void Pages::wifi(){
    clear();
	head();
	add(HTML_BODY_CONTDIV);
	add(HTML_BODY_GRIDDIV);
        add(HTML_BODY_CARDDIV);
            form_open(PAGES_WIFI_URL, HTML_POST);
                ena_dis("staena", "Wi-Fi Mode", extsett->staEN);
                add(HTML_BR);
                input_label("stassid", "Wi-Fi SSID", extsett->sta_ssid);
                add(HTML_BR);
                input_label("stapass", "Wi-Fi Password", extsett->sta_pass);
                add(HTML_BR);
                ena_dis("stadhcp", "DHCP", extsett->staDHCP);
                add(HTML_BR);
                if (extsett->staDHCP == 0){
                    input_label("statip", "Static IP", ip4(extsett->staIP));
                    add(HTML_BR);
                    input_label("gateip", "Gate", ip4(extsett->staGate));
                    add(HTML_BR);
                    input_label("subip", "Subnet", ip4(extsett->staSub));
                    add(HTML_BR);
                }
                submit_button("Apply");
                add(HTML_DO_RECON);
            form_close();
            add(HTML_BR);
            link_button(PAGES_MAIN_URL, "BACK");
		add(HTML_DIV_CLOSE);         
	add(HTML_DIV_CLOSE);
	add(HTML_DIV_CLOSE);
add(HTML_HB_CLOSE);
}

void Pages::rtcset(uint32_t time){
    uint32_t v;
    clear();
	head();
	add(HTML_BODY_CONTDIV);
	add(HTML_BODY_GRIDDIV);
        add(HTML_BODY_CARDDIV);
            form_open(PAGES_RTC_URL, HTML_POST);
                label("Time: "); add(addrtc(time));
                add(HTML_BR);
                
                add(HTML_BR);
                input_label("trctime", "SET TIME", (char*)tempbuff_->base());
                add(HTML_BR);
            submit_button("Apply");
            form_open(PAGES_RTC_URL, HTML_POST);    
                form_close();
                add(HTML_BR);
                ena_dis("rtcena", "RTC rtcEN", extsett->staEN);
                add(HTML_BR);

                input_label("rtc1ON", "OUT 1 ON", addrtc(extsett->rtc1ON));
                add(HTML_BR);
                input_label("rtc1OFF", "OUT 1 OFF", addrtc(extsett->rtc1OFF));
                add(HTML_BR);

                input_label("rtc2ON", "OUT 2 ON", addrtc(extsett->rtc2ON));
                add(HTML_BR);
                input_label("rtc2OFF", "OUT 2 OFF", addrtc(extsett->rtc2OFF));
                add(HTML_BR);

                submit_button("Apply");
            form_close();
            add(HTML_BR);
            link_button(PAGES_MAIN_URL, "BACK");
		add(HTML_DIV_CLOSE);         
	add(HTML_DIV_CLOSE);
	add(HTML_DIV_CLOSE);
add(HTML_HB_CLOSE);
}

void Pages::info(){
    hyperlink(HTML_HOMEPAGE_URL, (const char*)HTML_MODEL);
    add("\r\n<br>Device name: ");
    add(HTML_DEV_NAME);
    
    if (extsett->apEN == 0){
        add("\r\n<br>AP: Disable");
    } else {
        add("\r\n<br>AP: ");
        add(extsett->ap_ssid); add(", "); add(ip4(extsett->apIP));
    }

    add("\r\n<br>Wi-Fi: ");
    if (extsett->staEN == 0){
        add("Not active");
    } else {
        if (extsett->staDHCP == 0){
            add(extsett->sta_ssid);
            add(", "); add(ip4(extsett->staIP));
        } else {
            add(extsett->sta_ssid);
            add(", "); add(ip4(extsett->staDHCP_IP));
        }
    }

}

//-----------------------------------------------------------------
void Pages::addIoScript(){
    add("<script> function ioFunc(l){"
        "\r\ndocument.getElementById(\"ioline\").value = l;"
        "\r\ndocument.getElementById(\"myForm\").submit();"
        "} </script>");
}