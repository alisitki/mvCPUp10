
#include <stdio.h>
#include <string.h>
#include <driver/i2c.h>

#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "driver/rmt.h"
#include "driver/uart.h"
#include "driver/gpio.h"


#include "esp_system.h"
#include "nvs_flash.h"
#include "nvs.h"

#include "ir_tools.h"
#include "software_i2c.h"
#include "ds18b20.h"
#include "ch376.h"
#include "ekran.h"
#include "hicri.h"

#define satir divider
#define ir_delay 7        // burası 50 ms saniye ile çarpıyor
#define parlaklik_max 3  // max parlaklik
#define ekran_sure_max 60 // ekran max sure uzunlugu 99  olabilir 3 hanede 16 karakterden taşar4
#define ekran_sure_min 3  //
#define ayar_sure_sn 3    // ayar girildiğinde kaç saniye gözüksün animasyon hız ve ekran sure olayı
//////////////
// -- tarama delay 24 ve 16 karakterde farklı olabilir
// -- data basma sureleri hesabakatılınca

//////////////

bool DEBUG_MAIN = 1;
bool INFO_MAIN = 1;


char satir_1_data [18];
char satir_2_data [18];



// tüm bilgi bu deişkenlerin içerisinde tutulur
static char esma_data[10000];
static char ayet_data[10000];
static char hadis_data[10000];
static char vakit_data[10000];
static char mesaj_data[10000];
static char ortak_data[10000];

// toplam dosya uzunlukları tutulur
long esma_len;
long ayet_len;
long hadis_len;
long vakit_len;
long mesaj_len;
// kac adet satır oldugu tutulur
int esma_lines = 0;
int ayet_lines = 0;
int hadis_lines = 0;
int mesaj_lines = 0;
// kac adet sayfa oldugu tutulur
int esma_pages = 0;
int ayet_pages = 0;
int hadis_pages = 0;
int mesaj_pages = 0;

int divider;  // bu pano ebadına göre 4 veya 5 oluyor  bölme ve kalan hesaplayarak sayfa sayısı bulmak için



char *ekran_verisi = "\n\n\n\n\n"; // ekran fonksiyonuna bu degiskenle cıkıyoruz..
char *satir1_verisi = "                  "; 
char *satir2_verisi = "                  ";

// char imsak[4]={0,0,0,0};
// char sabah[4]={0,0,0,0};
// char ogle[4]={0,0,0,0};
// char ikindi[4]={0,0,0,0};
// char aksam[4]={0,0,0,0};
// char yatsi[4]={0,0,0,0};

char vakit_now[10] = {'-','-','-','-','-','-','0','0','0','0'}; // İKİNDİ1645 gibi tutar

int vakit_koordinat = 0;
int saat_ayar_level = 0;

int imsak_dec;
int sabah_dec;
int ogle_dec;
int ikindi_dec;
int aksam_dec;
int yatsi_dec;

int now_dec;

int kerahat_sabah = 0;
int kerahat_ogle = 0;
int kerahat_aksam = 0;

bool kerahat = 0;
bool im_gun = 0;
int hangi_vakit=0;
bool sec_bool=0;

bool ara_vakit_sayfa_bool = 1;

bool negatif = 0;

int sicaklik = 0; // temp_c değerini task içinde sicaklıga esitledik


//NVS ten okunan degıskenler
int32_t ekran_durum = 1; // value will default to 1, if not set yet in NVS
int32_t parlaklik_seviye = 5;
int32_t ekran_sure_sn = 5;
int32_t kerahat_bak = 1;
int32_t aravakit_bak = 0;

// degiskenler degisim gosterdi mi kontrolü için
int32_t ekran_durum_reg = 1;
int32_t parlaklik_seviye_reg = 5;
int32_t ekran_sure_sn_reg = 5;
int32_t kerahat_bak_reg = 1;
int32_t aravakit_bak_reg = 1;

int32_t ekran_durum_reg_sanal = 1;


int sayfa = 1;
int son_sayfa = 1; // ekran durumuna göre mesaj_pages ayet_pages degerini alıyor


// bu yığın içerisinden gerekli sayfayı satırı bulan algoritma için 4 degişken
int inc_counter;    
int buf_counter;
int ln_counter;
int target_ln;
//-------------------
char parlaklik_buffer[22] = {'P', 'A', 'R', 'L', 'A', 'K', 'L', 'I', 'K', ' ', ' ', ' ', ' ', ' ', ' ', '5', '\n', '\n', '\n', '\n', '\n', '\0'};
char sure_buffer[22] = {'E', 'K', 'R', 'A', 'N', ' ', 'S', 13, 'R', 'E', ' ', 'S', 'N', ' ', '0', '5', '\n', '\n', '\n', '\n', '\n', '\0'};
char kerahat_buffer[22] = {'K', 'E', 'R', 'A', 'H', 'A', 'T', ' ', ' ', ' ', ' ', ' ', 'A', 3, 'I', 'K', '\n', '\n', '\n', '\n', '\n', '\0'};
char aravakit_buffer[22] = {'V', 'A', 'K', 221, 'T', 'L', 'E', 'R', ' ', ' ', 'K', 'A', 'P', 'A', 'L', 'I', '\n', '\n', '\n', '\n', '\n', '\0'};

char x_mesaj_buffer[22]       = {'M', 'E', 'S', 'A', 'J', ' ', 'M', 'O', 'D', 'U', ' ', ' ', ' ', ' ', ' ', ' ', '\n', '\n', '\n', '\n', '\n', '\0'};
char x_ayet_buffer[22]       = {'A', 'Y', 'E', 'T', ' ', 'M', 'O', 'D', 'U', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '\n', '\n', '\n', '\n', '\n', '\0'};
char x_hadis_buffer[22]      = {'H', 'A', 'D', 221, 'S', ' ', 'M', 'O', 'D', 'U', ' ', ' ', ' ', ' ', ' ', ' ', '\n', '\n', '\n', '\n', '\n', '\0'};
char x_esma_buffer[22]       = {'E', 'S', 'M', 'A', ' ', 'M', 'O', 'D', 'U', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '\n', '\n', '\n', '\n', '\n', '\0'};
char x_vakitmatik_buffer[22] = {'V', 'A', 'K', 221, 'T', 'M', 'A', 'T', 221, 'K', ' ', 'M', 'O', 'D', 'U', ' ', '\n', '\n', '\n', '\n', '\n', '\0'};

char veri_buffer[110]; // max 1 sayfalık size sonrasında ekran degiskenine atılıyor

int ir_gelen = 0;        // IR var
uint32_t ir_cmd = 0;     // IR var

int degisim = 0;        // IR den veri geldi ekran durumu değişti mi kontrolü

bool animation = false;  // her sayfa degişiminde  (animation =! animation)  

int ayar_geldi = 0; // 1 se ekran sure ayarı geldi 2 ise animasyon hız ayarı


bool saat_yazacak = false;
int  saat_menu = 0;

int saat_w = 0;
int dakika_w = 0;
int gun_w = 0;
int ay_w = 0;
int yil_w = 0;






// defines for DS18b20       //
static const char *TAG_temp= "temp";
static const gpio_num_t SENSOR_GPIO = 26;
static const int MAX_SENSORS = 2;
static const int RESCAN_INTERVAL = 1;


//--------------------------//


// defines for DS1307        //
static const char *TAG_time = "time";

#define saniye  ds1307time[0]
#define dakika  ds1307time[1]
#define saat    ds1307time[2]
#define hgun    ds1307time[3]
#define gun     ds1307time[4]
#define ay      ds1307time[5]
#define yil     ds1307time[6]

uint8_t ds1307time[7];

//--------------------------//


// defines for RMT (ir_nec) //
static const char *TAG_ir = "Ir";
static rmt_channel_t example_rx_channel = 1;
uint32_t addrx = 0; 
uint32_t cmd = 0;
size_t lengthx = 0;
bool repeat = false;
RingbufHandle_t rb = NULL;
rmt_item32_t *items = NULL;



//--------------------------//




// char *satir2_verisi = "ABCDEFGHIJKLMNOPRS";
// char *ekran_verisi = "A23456789012345678\nB23456789012345678\nC23456789012345678\nD23456789012345678\nE23456789012345678\n"; // ekran fonksiyonuna bu degiskenle cıkıyoruz..
// char *satir1_verisi = "123456789012345678"; 
// char asd;


// bool animation = false;  // her sayfa degişiminde  (animation =! animation)  
// int32_t animasyon_seviye = 5;