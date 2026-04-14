
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "driver/gpio.h"
#include "ekran_degiskenler.h"

#define yatay_modul 4
#define dikey_modul 4
#define dikey_nokta 64

int animasyon_counter = 0;
int animasyon_counter2 = 0;

bool animasyon_gelen_reg = false;

int animasyon = 0;

// 4*4 p10 modül 18 karakter 4 satir

const int yatay_nokta = yatay_modul * 128;

uint32_t ekran_yerlesim[dikey_nokta][yatay_modul];

uint8_t satir1_yatay_karakter[19]; // 18 karakter
uint8_t satir2_yatay_karakter[19];
uint8_t yatay_karakter[5][18];
uint8_t yatay_karakter_yedek[5][18];

void tarama_kapat()
{
    gpio_set_level(OE, 0);
}
//----------------------------------
void ekran_yerlesim_temizle()
{
    for (int i = 0; i < dikey_nokta; i++)
    {
        for (int j = 0; j < yatay_modul; j++)
            ekran_yerlesim[i][j] = 0;
    }
}
//----------------------------------
void ekran_tarama(int tarama, int sure)
{

    switch (tarama)
    {
    case 1:
        gpio_set_level(T_A, 0);
        gpio_set_level(T_B, 0);
        esp_rom_delay_us(1);
        gpio_set_level(OE, 1);
        break;
    case 2:
        gpio_set_level(T_A, 1);
        gpio_set_level(T_B, 0);
        esp_rom_delay_us(1);
        gpio_set_level(OE, 1);
        break;
    case 3:
        gpio_set_level(T_A, 0);
        gpio_set_level(T_B, 1);
        esp_rom_delay_us(1);
        gpio_set_level(OE, 1);
        break;
    case 4:
        gpio_set_level(T_A, 1);
        gpio_set_level(T_B, 1);
        esp_rom_delay_us(1);
        gpio_set_level(OE, 1);
        break;
    default:
        gpio_set_level(OE, 0);
        break;
    }

    esp_rom_delay_us(sure);

    // vTaskDelay(1000 / portTICK_PERIOD_MS);
}
//----------------------------------
void ekran_gpio_init(void)  
{
    gpio_reset_pin(latch);
    gpio_reset_pin(clock);

    gpio_reset_pin(data_1);
    gpio_reset_pin(data_2);
    gpio_reset_pin(data_3);
    gpio_reset_pin(data_4);

    gpio_reset_pin(T_A);
    gpio_reset_pin(T_B);

    gpio_reset_pin(OE);

    gpio_set_direction(latch, GPIO_MODE_OUTPUT_OD);
    gpio_set_direction(clock, GPIO_MODE_OUTPUT_OD);
    gpio_set_direction(data_1, GPIO_MODE_OUTPUT_OD);
    gpio_set_direction(data_2, GPIO_MODE_OUTPUT_OD);
    gpio_set_direction(data_3, GPIO_MODE_OUTPUT_OD);
    gpio_set_direction(data_4, GPIO_MODE_OUTPUT_OD);

    gpio_set_direction(T_A, GPIO_MODE_OUTPUT_OD);
    gpio_set_direction(T_B, GPIO_MODE_OUTPUT_OD);

    gpio_set_direction(OE, GPIO_MODE_OUTPUT_OD);

    gpio_set_level(clock, 0);
    gpio_set_level(latch, 0);

    gpio_set_level(OE, 0);

    ekran_yerlesim_temizle();
}
//----------------------------------
void clock_bas()
{
    gpio_set_level(clock, 0);
    esp_rom_delay_us(1); // gecikme olmalı
    gpio_set_level(clock, 1);
    esp_rom_delay_us(1); // gecikme olmalı 2side olmazsa calısmıyor
}
//----------------------------------
void veri_ayikla(char *veri, int nokta_sayisi, int satir_sayisi, char *veri_satir1, char *veri_satir2)
{
    // burada satır satır veriler ayıklanıyor

    bool devam = 1;
    int line_counter = 0;
    int counter = 0;
    int veri_counter = 0;

    while (devam)
    {
        if (veri[veri_counter] != '\n') // veri içerisinde \n newline arıyor
        {
            yatay_karakter[line_counter][counter] = veri[veri_counter];
            counter++;
            veri_counter++;
        }
        else
        {

            for (int i = counter; i < nokta_sayisi; i++)
                yatay_karakter[line_counter][i] = ' '; // yazılmayan kadar bosluk ekledik

            line_counter++;
            veri_counter++;
            counter = 0;

            if (line_counter == satir_sayisi) // tüm satırlar okundu döngüden çık
                devam = 0;
        }
    }

    for (int i = 0; i < nokta_sayisi; i++)
    {
        satir1_yatay_karakter[i] = veri_satir1[i];
        satir2_yatay_karakter[i] = veri_satir2[i];
    }
}
//----------------------------------
void ekran_data(int tarama, char *veri, int animes, char *veri_satir1, char *veri_satir2)
{

    bool data;

    int nokta_sayisi;
    int satir_sayisi;

    nokta_sayisi = 18;
    satir_sayisi = 5;

    gpio_set_level(latch, 0);

    veri_ayikla(veri, nokta_sayisi, satir_sayisi, veri_satir1, veri_satir2);

    for (int i = 0; i < nokta_sayisi; i++)
    {

        satir1_yatay_karakter[i] = Font[satir1_yatay_karakter[i]][tarama];
        satir2_yatay_karakter[i] = Font[satir2_yatay_karakter[i]][tarama];

        yatay_karakter[0][i] = Font[yatay_karakter[0][i]][tarama];
        yatay_karakter[1][i] = Font[yatay_karakter[1][i]][tarama];
        yatay_karakter[2][i] = Font[yatay_karakter[2][i]][tarama];
        yatay_karakter[3][i] = Font[yatay_karakter[3][i]][tarama];
        yatay_karakter[4][i] = Font[yatay_karakter[4][i]][tarama];

        for (int j = 5; j > 0; j--)
        {

            data = (satir1_yatay_karakter[i] >> (j - 1)) & 0x01;
            gpio_set_level(data_1, data);

            data = (satir2_yatay_karakter[i] >> (j - 1)) & 0x01;
            gpio_set_level(data_2, data);

            data = (yatay_karakter[0][i] >> (j - 1)) & 0x01;
            gpio_set_level(data_3, data);

            data = (yatay_karakter[1][i] >> (j - 1)) & 0x01;
            gpio_set_level(data_4, data);

            clock_bas();
        }
    }

    gpio_set_level(latch, 1);
}
//----------------------------------

void ekran(char *veri, char *veri_satir1, char *veri_satir2, bool animasyon_gelen, int animasyon_level)
{
    int anime = 0;

    for (int tarama = 0; tarama < 8; tarama++)
    {

        ekran_data(tarama, veri, anime, veri_satir1, veri_satir2);
        ekran_tarama(tarama, 1);
    }
}
//----------------------------------

void p10_data_bas(int32_t parlaklik)
{

    bool data;
    int cnt = 0;
    int cnt2 = 0;
    int sure = 0;
    for (int t = 1; t < 5; t++)
    {
        gpio_set_level(latch, 0);
        esp_rom_delay_us(1); // gecikme olmalı

            for (int y = 0; y < yatay_modul; y++) //
            {                                     // yatay_modul kez data bastı
                for (int j = 0; j < 4; j++)
                { // 4 adet 32 bit basti
                    for (int i = 0; i < 4; i++)
                    { // 4 adet 8 bit bastı
                        //---------------------------------------------------------------------
                        data = (ekran_yerlesim[((11 + t) + 0) - cnt][y] >> (31 - cnt2)) & 0x01;
                        gpio_set_level(data_1, !data);
                        data = (ekran_yerlesim[((11 + t) + 16) - cnt][y] >> (31 - cnt2)) & 0x01;
                        gpio_set_level(data_2, !data);
                        data = (ekran_yerlesim[((11 + t) + 32) - cnt][y] >> (31 - cnt2)) & 0x01;
                        gpio_set_level(data_3, !data);
                        data = (ekran_yerlesim[((11 + t) + 48) - cnt][y] >> (31 - cnt2)) & 0x01;
                        gpio_set_level(data_4, !data);
                        clock_bas();
                        //---------------------------------------------------------------------
                        data = (ekran_yerlesim[((11 + t) + 0) - cnt][y] >> (30 - cnt2)) & 0x01;
                        gpio_set_level(data_1, !data);
                        data = (ekran_yerlesim[((11 + t) + 16) - cnt][y] >> (30 - cnt2)) & 0x01;
                        gpio_set_level(data_2, !data);
                        data = (ekran_yerlesim[((11 + t) + 32) - cnt][y] >> (30 - cnt2)) & 0x01;
                        gpio_set_level(data_3, !data);
                        data = (ekran_yerlesim[((11 + t) + 48) - cnt][y] >> (30 - cnt2)) & 0x01;
                        gpio_set_level(data_4, !data);
                        clock_bas();
                        //---------------------------------------------------------------------
                        data = (ekran_yerlesim[((11 + t) + 0) - cnt][y] >> (29 - cnt2)) & 0x01;
                        gpio_set_level(data_1, !data);
                        data = (ekran_yerlesim[((11 + t) + 16) - cnt][y] >> (29 - cnt2)) & 0x01;
                        gpio_set_level(data_2, !data);
                        data = (ekran_yerlesim[((11 + t) + 32) - cnt][y] >> (29 - cnt2)) & 0x01;
                        gpio_set_level(data_3, !data);
                        data = (ekran_yerlesim[((11 + t) + 48) - cnt][y] >> (29 - cnt2)) & 0x01;
                        gpio_set_level(data_4, !data);
                        clock_bas();
                        //---------------------------------------------------------------------
                        data = (ekran_yerlesim[((11 + t) + 0) - cnt][y] >> (28 - cnt2)) & 0x01;
                        gpio_set_level(data_1, !data);
                        data = (ekran_yerlesim[((11 + t) + 16) - cnt][y] >> (28 - cnt2)) & 0x01;
                        gpio_set_level(data_2, !data);
                        data = (ekran_yerlesim[((11 + t) + 32) - cnt][y] >> (28 - cnt2)) & 0x01;
                        gpio_set_level(data_3, !data);
                        data = (ekran_yerlesim[((11 + t) + 48) - cnt][y] >> (28 - cnt2)) & 0x01;
                        gpio_set_level(data_4, !data);
                        clock_bas();
                        //---------------------------------------------------------------------
                        data = (ekran_yerlesim[((11 + t) + 0) - cnt][y] >> (27 - cnt2)) & 0x01;
                        gpio_set_level(data_1, !data);
                        data = (ekran_yerlesim[((11 + t) + 16) - cnt][y] >> (27 - cnt2)) & 0x01;
                        gpio_set_level(data_2, !data);
                        data = (ekran_yerlesim[((11 + t) + 32) - cnt][y] >> (27 - cnt2)) & 0x01;
                        gpio_set_level(data_3, !data);
                        data = (ekran_yerlesim[((11 + t) + 48) - cnt][y] >> (27 - cnt2)) & 0x01;
                        gpio_set_level(data_4, !data);
                        clock_bas();
                        //---------------------------------------------------------------------
                        data = (ekran_yerlesim[((11 + t) + 0) - cnt][y] >> (26 - cnt2)) & 0x01;
                        gpio_set_level(data_1, !data);
                        data = (ekran_yerlesim[((11 + t) + 16) - cnt][y] >> (26 - cnt2)) & 0x01;
                        gpio_set_level(data_2, !data);
                        data = (ekran_yerlesim[((11 + t) + 32) - cnt][y] >> (26 - cnt2)) & 0x01;
                        gpio_set_level(data_3, !data);
                        data = (ekran_yerlesim[((11 + t) + 48) - cnt][y] >> (26 - cnt2)) & 0x01;
                        gpio_set_level(data_4, !data);
                        clock_bas();
                        //---------------------------------------------------------------------
                        data = (ekran_yerlesim[((11 + t) + 0) - cnt][y] >> (25 - cnt2)) & 0x01;
                        gpio_set_level(data_1, !data);
                        data = (ekran_yerlesim[((11 + t) + 16) - cnt][y] >> (25 - cnt2)) & 0x01;
                        gpio_set_level(data_2, !data);
                        data = (ekran_yerlesim[((11 + t) + 32) - cnt][y] >> (25 - cnt2)) & 0x01;
                        gpio_set_level(data_3, !data);
                        data = (ekran_yerlesim[((11 + t) + 48) - cnt][y] >> (25 - cnt2)) & 0x01;
                        gpio_set_level(data_4, !data);
                        clock_bas();
                        //---------------------------------------------------------------------
                        data = (ekran_yerlesim[((11 + t) + 0) - cnt][y] >> (24 - cnt2)) & 0x01;
                        gpio_set_level(data_1, !data);
                        data = (ekran_yerlesim[((11 + t) + 16) - cnt][y] >> (24 - cnt2)) & 0x01;
                        gpio_set_level(data_2, !data);
                        data = (ekran_yerlesim[((11 + t) + 32) - cnt][y] >> (24 - cnt2)) & 0x01;
                        gpio_set_level(data_3, !data);
                        data = (ekran_yerlesim[((11 + t) + 48) - cnt][y] >> (24 - cnt2)) & 0x01;
                        gpio_set_level(data_4, !data);
                        clock_bas();
                        //---------------------------------------------------------------------
                        cnt = cnt + 4;
                    }
                    cnt = 0;
                    cnt2 = cnt2 + 8;
                }
            }
     

        gpio_set_level(OE, 0);
        esp_rom_delay_us(1); // gecikme olmalı
        gpio_set_level(latch, 1);
        esp_rom_delay_us(1); // gecikme olmalı



        if (parlaklik == 1)
            
            sure = 500;
        if (parlaklik == 2)
            
            sure = 2000;
        if (parlaklik == 3)
            sure = 100;
        ekran_tarama(t, sure);
        if (parlaklik < 3)
            gpio_set_level(OE, 0);
             esp_rom_delay_us(1); // gecikme olmalı
    }
}

void ekran_yerlestir()
{

    int kaydir = 24;
    int modul_no = 3;

    // yarım karakter alınıyor 4. modül
    for (int i = 0; i < 7; i++) //
    {
        ekran_yerlesim[i][modul_no] = ekran_yerlesim[i][modul_no] | ((Font[satir1_yatay_karakter[13]][i] & 0x03) << 30);
        ekran_yerlesim[i + 9][modul_no] = ekran_yerlesim[i + 9][modul_no] | ((Font[satir2_yatay_karakter[13]][i] & 0x03) << 30);

        ekran_yerlesim[i + 16][modul_no] = ekran_yerlesim[i + 16][modul_no] | ((Font[yatay_karakter[0][13]][i] & 0x01) << 31);
        ekran_yerlesim[i + 26][modul_no] = ekran_yerlesim[i + 26][modul_no] | ((Font[yatay_karakter[1][13]][i] & 0x01) << 31);
        ekran_yerlesim[i + 36][modul_no] = ekran_yerlesim[i + 36][modul_no] | ((Font[yatay_karakter[2][13]][i] & 0x01) << 31);
        ekran_yerlesim[i + 46][modul_no] = ekran_yerlesim[i + 46][modul_no] | ((Font[yatay_karakter[3][13]][i] & 0x01) << 31);
        ekran_yerlesim[i + 56][modul_no] = ekran_yerlesim[i + 56][modul_no] | ((Font[yatay_karakter[4][13]][i] & 0x01) << 31);
    }

    for (int x = 14; x < 18; x++)
    { // 4. modül  4 tam karakter alıyor 1 yarım sondan

        for (int i = 0; i < 7; i++)
        { // fonttan 7 sıra çekmek için
            ekran_yerlesim[i][modul_no] = ekran_yerlesim[i][modul_no] | (Font[satir1_yatay_karakter[x]][i] << (kaydir - 1));
            ekran_yerlesim[i + 9][modul_no] = ekran_yerlesim[i + 9][modul_no] | (Font[satir2_yatay_karakter[x]][i] << (kaydir - 1));

            ekran_yerlesim[i + 16][modul_no] = ekran_yerlesim[i + 16][modul_no] | (Font[yatay_karakter[0][x]][i] << kaydir);
            ekran_yerlesim[i + 26][modul_no] = ekran_yerlesim[i + 26][modul_no] | (Font[yatay_karakter[1][x]][i] << kaydir);
            ekran_yerlesim[i + 36][modul_no] = ekran_yerlesim[i + 36][modul_no] | (Font[yatay_karakter[2][x]][i] << kaydir);
            ekran_yerlesim[i + 46][modul_no] = ekran_yerlesim[i + 46][modul_no] | (Font[yatay_karakter[3][x]][i] << kaydir);
            ekran_yerlesim[i + 56][modul_no] = ekran_yerlesim[i + 56][modul_no] | (Font[yatay_karakter[4][x]][i] << kaydir);
        }

        kaydir = kaydir - 7;
    }

    modul_no = 2;
    kaydir = 27;
    for (int x = 9; x < 13; x++)
    { // 3. modül  4 tam karakter alıyor 1 yarım sondan

        for (int i = 0; i < 7; i++)
        { // fonttan 7 sıra çekmek için
            ekran_yerlesim[i][modul_no] = ekran_yerlesim[i][modul_no] | (Font[satir1_yatay_karakter[x]][i] << (kaydir - 1));
            ekran_yerlesim[i + 9][modul_no] = ekran_yerlesim[i + 9][modul_no] | (Font[satir2_yatay_karakter[x]][i] << (kaydir - 1));

            ekran_yerlesim[i + 16][modul_no] = ekran_yerlesim[i + 16][modul_no] | (Font[yatay_karakter[0][x]][i] << kaydir);
            ekran_yerlesim[i + 26][modul_no] = ekran_yerlesim[i + 26][modul_no] | (Font[yatay_karakter[1][x]][i] << kaydir);
            ekran_yerlesim[i + 36][modul_no] = ekran_yerlesim[i + 36][modul_no] | (Font[yatay_karakter[2][x]][i] << kaydir);
            ekran_yerlesim[i + 46][modul_no] = ekran_yerlesim[i + 46][modul_no] | (Font[yatay_karakter[3][x]][i] << kaydir);
            ekran_yerlesim[i + 56][modul_no] = ekran_yerlesim[i + 56][modul_no] | (Font[yatay_karakter[4][x]][i] << kaydir);
        }

        kaydir = kaydir - 7;
    }

    // yarım karakter alınıyor 3. modül için 4 nokta alacak
    for (int i = 0; i < 7; i++) //
    {
        ekran_yerlesim[i][modul_no] = ekran_yerlesim[i][modul_no] | (Font[satir1_yatay_karakter[13]][i] >> 2);
        ekran_yerlesim[i + 9][modul_no] = ekran_yerlesim[i + 9][modul_no] | (Font[satir2_yatay_karakter[13]][i] >> 2);

        ekran_yerlesim[i + 16][modul_no] = ekran_yerlesim[i + 16][modul_no] | (Font[yatay_karakter[0][13]][i] >> 1);
        ekran_yerlesim[i + 26][modul_no] = ekran_yerlesim[i + 26][modul_no] | (Font[yatay_karakter[1][13]][i] >> 1);

        ekran_yerlesim[i + 36][modul_no] = ekran_yerlesim[i + 36][modul_no] | (Font[yatay_karakter[2][13]][i] >> 1);
        ekran_yerlesim[i + 46][modul_no] = ekran_yerlesim[i + 46][modul_no] | (Font[yatay_karakter[3][13]][i] >> 1);
        ekran_yerlesim[i + 56][modul_no] = ekran_yerlesim[i + 56][modul_no] | (Font[yatay_karakter[4][13]][i] >> 1);
    }

    modul_no = 1;

    kaydir = 23;
    // yarım karakter alınıyor 2. modül
    for (int i = 0; i < 7; i++) //
    {
        ekran_yerlesim[i][modul_no] = ekran_yerlesim[i][modul_no] | ((Font[satir1_yatay_karakter[4]][i] & 0x07) << 29);
        ekran_yerlesim[i + 9][modul_no] = ekran_yerlesim[i + 9][modul_no] | ((Font[satir2_yatay_karakter[4]][i] & 0x07) << 29);

        ekran_yerlesim[i + 16][modul_no] = ekran_yerlesim[i + 16][modul_no] | ((Font[yatay_karakter[0][4]][i] & 0x03) << 30);
        ekran_yerlesim[i + 26][modul_no] = ekran_yerlesim[i + 26][modul_no] | ((Font[yatay_karakter[1][4]][i] & 0x03) << 30);
        ekran_yerlesim[i + 36][modul_no] = ekran_yerlesim[i + 36][modul_no] | ((Font[yatay_karakter[2][4]][i] & 0x03) << 30);
        ekran_yerlesim[i + 46][modul_no] = ekran_yerlesim[i + 46][modul_no] | ((Font[yatay_karakter[3][4]][i] & 0x03) << 30);
        ekran_yerlesim[i + 56][modul_no] = ekran_yerlesim[i + 56][modul_no] | ((Font[yatay_karakter[4][4]][i] & 0x03) << 30);
    }

    for (int x = 5; x < 9; x++)
    { // 2. modül 1 yarım bastan 4 tam karakter alıyor

        for (int i = 0; i < 7; i++)
        { // fonttan 7 sıra çekmek için
            ekran_yerlesim[i][modul_no] = ekran_yerlesim[i][modul_no] | (Font[satir1_yatay_karakter[x]][i] << (kaydir - 1));
            ekran_yerlesim[i + 9][modul_no] = ekran_yerlesim[i + 9][modul_no] | (Font[satir2_yatay_karakter[x]][i] << (kaydir - 1));

            ekran_yerlesim[i + 16][modul_no] = ekran_yerlesim[i + 16][modul_no] | (Font[yatay_karakter[0][x]][i] << kaydir);
            ekran_yerlesim[i + 26][modul_no] = ekran_yerlesim[i + 26][modul_no] | (Font[yatay_karakter[1][x]][i] << kaydir);
            ekran_yerlesim[i + 36][modul_no] = ekran_yerlesim[i + 36][modul_no] | (Font[yatay_karakter[2][x]][i] << kaydir);
            ekran_yerlesim[i + 46][modul_no] = ekran_yerlesim[i + 46][modul_no] | (Font[yatay_karakter[3][x]][i] << kaydir);
            ekran_yerlesim[i + 56][modul_no] = ekran_yerlesim[i + 56][modul_no] | (Font[yatay_karakter[4][x]][i] << kaydir);
        }

        kaydir = kaydir - 7;
    }

    //
    modul_no = 0;
    kaydir = 26;
    for (int x = 0; x < 4; x++)
    { // ilk modül 4 tam , 1 yarım karakter alıyor

        for (int i = 0; i < 7; i++)
        { // fonttan 7 sıra çekmek için
            ekran_yerlesim[i][modul_no] = ekran_yerlesim[i][modul_no] | (Font[satir1_yatay_karakter[x]][i] << (kaydir - 1));
            ekran_yerlesim[i + 9][modul_no] = ekran_yerlesim[i + 9][modul_no] | (Font[satir2_yatay_karakter[x]][i] << (kaydir - 1));

            ekran_yerlesim[i + 16][modul_no] = ekran_yerlesim[i + 16][modul_no] | (Font[yatay_karakter[0][x]][i] << kaydir);
            ekran_yerlesim[i + 26][modul_no] = ekran_yerlesim[i + 26][modul_no] | (Font[yatay_karakter[1][x]][i] << kaydir);

            ekran_yerlesim[i + 36][modul_no] = ekran_yerlesim[i + 36][modul_no] | (Font[yatay_karakter[2][x]][i] << kaydir);
            ekran_yerlesim[i + 46][modul_no] = ekran_yerlesim[i + 46][modul_no] | (Font[yatay_karakter[3][x]][i] << kaydir);
            ekran_yerlesim[i + 56][modul_no] = ekran_yerlesim[i + 56][modul_no] | (Font[yatay_karakter[4][x]][i] << kaydir);
        }

        kaydir = kaydir - 7;
    }

    // yarım karakter alınıyor
    for (int i = 0; i < 7; i++) //
    {
        ekran_yerlesim[i][modul_no] = ekran_yerlesim[i][modul_no] | (Font[satir1_yatay_karakter[4]][i] >> 3);
        ekran_yerlesim[i + 9][modul_no] = ekran_yerlesim[i + 9][modul_no] | (Font[satir2_yatay_karakter[4]][i] >> 3);

        ekran_yerlesim[i + 16][modul_no] = ekran_yerlesim[i + 16][modul_no] | (Font[yatay_karakter[0][4]][i] >> 2);
        ekran_yerlesim[i + 26][modul_no] = ekran_yerlesim[i + 26][modul_no] | (Font[yatay_karakter[1][4]][i] >> 2);

        ekran_yerlesim[i + 36][modul_no] = ekran_yerlesim[i + 36][modul_no] | (Font[yatay_karakter[2][4]][i] >> 2);
        ekran_yerlesim[i + 46][modul_no] = ekran_yerlesim[i + 46][modul_no] | (Font[yatay_karakter[3][4]][i] >> 2);
        ekran_yerlesim[i + 56][modul_no] = ekran_yerlesim[i + 56][modul_no] | (Font[yatay_karakter[4][4]][i] >> 2);
    }
}

void ekran_p10(char *veri, char *veri_satir1, char *veri_satir2, int32_t parlaklik,int32_t e_durum)
{
    int nokta_sayisi;
    int satir_sayisi;
    nokta_sayisi = 18;
    satir_sayisi = 5;

    veri_ayikla(veri, nokta_sayisi, satir_sayisi, veri_satir1, veri_satir2);

    ekran_yerlesim_temizle();

    ekran_yerlestir();

    // if(e_durum == 4) {
        
    //     ekran_yerlesim[24][0] = 0xAAAAAAAA;
    //     ekran_yerlesim[24][1]= 0xAAAAAAAA;
    //     ekran_yerlesim[24][2]= 0xAAAAAAAA;
    //     ekran_yerlesim[24][3]= 0xAAAAAAAA;
    // }

    p10_data_bas(parlaklik);
}
