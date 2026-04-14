#include "main.h"

int hatasay;

void write_time(int min, int hour, int day, int month, int year)
{
    saat_yazacak = 0;
    sw_i2c_master_start();
    sw_i2c_master_write_byte((SLAVE_ADDRESS << 1) | I2C_MASTER_WRITE); // yazacak
    sw_i2c_master_write_byte(0);                                       // 0. address ten baslayacka
    sw_i2c_master_write_byte(0);                                       // saniye
    sw_i2c_master_write_byte(min);                                     // dakika
    sw_i2c_master_write_byte(hour);                                    // saat
    sw_i2c_master_write_byte(0);                                       // haftanın günü
    sw_i2c_master_write_byte(day);                                     // gün
    sw_i2c_master_write_byte(month);                                   // ay
    sw_i2c_master_write_byte(year);                                    // yıl
    sw_i2c_master_stop();
}

int BCDConversion(int n)
{

    if ((n > 9) && (n < 20))
    {
        n = n + 6;
        return n;
    }
    if ((n > 19) && (n < 30))
    {

        n = n + 12;
        return n;
    }
    if ((n > 29) && (n < 40))
    {

        n = n + 18;
        return n;
    }
    if ((n > 39) && (n < 50))
    {

        n = n + 24;
        return n;
    }
    if ((n > 49) && (n < 60))
    {

        n = n + 30;
        return n;
    }

    return n;
}

void durum_func()
{

    target_ln = (sayfa - 1) * satir;
    if (ekran_durum == 5)
        target_ln = 0;
    inc_counter = 0;
    buf_counter = 0;

    while (target_ln)
    {
        if (ortak_data[inc_counter] == '\n')
        {
            target_ln--;
        }

        inc_counter++;
    }

    target_ln = satir;

    while (target_ln)
    {
        veri_buffer[buf_counter] = ortak_data[inc_counter];

        buf_counter++;
        inc_counter++;

        if (ortak_data[inc_counter] == '\n')
            target_ln--;
    }

    veri_buffer[buf_counter] = ortak_data[inc_counter];

    veri_buffer[buf_counter + 1] = '\0';
}

void vakitmatik_mode(int v_ct, bool imsak_gunes)
{

    // 0 imsak 1 gunes
    ortak_data[0] = ' ';
    ortak_data[1] = ' ';
    ortak_data[2] = ' ';

    if (imsak_gunes)
    {

        if ((sec_bool) && (hangi_vakit == 1))
        {
            ortak_data[3] = ' ';
            ortak_data[4] = ' ';
            ortak_data[5] = ' ';
            ortak_data[6] = ' ';
            ortak_data[7] = ' ';
            ortak_data[8] = ' ';
            ortak_data[9] = ' ';
        }
        else
        {
            ortak_data[3] = 221;
            ortak_data[4] = 'M';
            ortak_data[5] = 'S';
            ortak_data[6] = 'A';
            ortak_data[7] = 'K';
            ortak_data[8] = ' ';
            ortak_data[9] = ' ';
        }

        ortak_data[10] = vakit_data[v_ct];
        ortak_data[11] = vakit_data[v_ct + 1];
        ortak_data[12] = ':';
        ortak_data[13] = vakit_data[v_ct + 2];
        ortak_data[14] = vakit_data[v_ct + 3];
    }
    else
    {

        if ((sec_bool) && (hangi_vakit == 2))
        {
            ortak_data[3] = ' ';
            ortak_data[4] = ' ';
            ortak_data[5] = ' ';
            ortak_data[6] = ' ';
            ortak_data[7] = ' ';
            ortak_data[8] = ' ';
            ortak_data[9] = ' ';
        }
        else
        {

            ortak_data[3] = 'G';
            ortak_data[4] = 220;
            ortak_data[5] = 'N';
            ortak_data[6] = 'E';
            ortak_data[7] = 222;
            ortak_data[8] = ' ';
            ortak_data[9] = ' ';
        }
        ortak_data[10] = vakit_data[v_ct + 4];
        ortak_data[11] = vakit_data[v_ct + 5];
        ortak_data[12] = ':';
        ortak_data[13] = vakit_data[v_ct + 6];
        ortak_data[14] = vakit_data[v_ct + 7];
    }
    ortak_data[15] = '\n';

    ortak_data[16] = ' ';
    ortak_data[17] = ' ';
    ortak_data[18] = ' ';

    if ((sec_bool) && (hangi_vakit == 3))
    {
        ortak_data[19] = ' ';
        ortak_data[20] = ' ';
        ortak_data[21] = ' ';
        ortak_data[22] = ' ';
    }
    else
    {

        ortak_data[19] = 214;
        ortak_data[20] = 208;
        ortak_data[21] = 'L';
        ortak_data[22] = 'E';
    }
    ortak_data[23] = ' ';
    ortak_data[24] = ' ';
    ortak_data[25] = ' ';
    ortak_data[26] = vakit_data[v_ct + 8];
    ortak_data[27] = vakit_data[v_ct + 9];
    ortak_data[28] = ':';
    ortak_data[29] = vakit_data[v_ct + 10];
    ortak_data[30] = vakit_data[v_ct + 11];

    ortak_data[31] = '\n';

    ortak_data[32] = ' ';
    ortak_data[33] = ' ';
    ortak_data[34] = ' ';

    if ((sec_bool) && (hangi_vakit == 4))
    {
        ortak_data[35] = ' ';
        ortak_data[36] = ' ';
        ortak_data[37] = ' ';
        ortak_data[38] = ' ';
        ortak_data[39] = ' ';
        ortak_data[40] = ' ';
    }
    else
    {

        ortak_data[35] = 221;
        ortak_data[36] = 'K';
        ortak_data[37] = 221;
        ortak_data[38] = 'N';
        ortak_data[39] = 'D';
        ortak_data[40] = 221;
    }
    ortak_data[41] = ' ';
    ortak_data[42] = vakit_data[v_ct + 12];
    ortak_data[43] = vakit_data[v_ct + 13];
    ortak_data[44] = ':';
    ortak_data[45] = vakit_data[v_ct + 14];
    ortak_data[46] = vakit_data[v_ct + 15];

    ortak_data[47] = '\n';

    ortak_data[48] = ' ';
    ortak_data[49] = ' ';
    ortak_data[50] = ' ';
    if ((sec_bool) && (hangi_vakit == 5))
    {
        ortak_data[51] = ' ';
        ortak_data[52] = ' ';
        ortak_data[53] = ' ';
        ortak_data[54] = ' ';
        ortak_data[55] = ' ';
    }
    else
    {
        ortak_data[51] = 'A';
        ortak_data[52] = 'K';
        ortak_data[53] = 222;
        ortak_data[54] = 'A';
        ortak_data[55] = 'M';
    }
    ortak_data[56] = ' ';
    ortak_data[57] = ' ';
    ortak_data[58] = vakit_data[v_ct + 16];
    ortak_data[59] = vakit_data[v_ct + 17];
    ortak_data[60] = ':';
    ortak_data[61] = vakit_data[v_ct + 18];
    ortak_data[62] = vakit_data[v_ct + 19];

    ortak_data[63] = '\n';

    ortak_data[64] = ' ';
    ortak_data[65] = ' ';
    ortak_data[66] = ' ';
    if ((sec_bool) && (hangi_vakit == 6))
    {
        ortak_data[67] = ' ';
        ortak_data[68] = ' ';
        ortak_data[69] = ' ';
        ortak_data[70] = ' ';
        ortak_data[71] = ' ';
    }
    else
    {
        ortak_data[67] = 'Y';
        ortak_data[68] = 'A';
        ortak_data[69] = 'T';
        ortak_data[70] = 'S';
        ortak_data[71] = 'I';
    }
    ortak_data[72] = ' ';
    ortak_data[73] = ' ';
    ortak_data[74] = vakit_data[v_ct + 20];
    ortak_data[75] = vakit_data[v_ct + 21];
    ortak_data[76] = ':';
    ortak_data[77] = vakit_data[v_ct + 22];
    ortak_data[78] = vakit_data[v_ct + 23];

    ortak_data[79] = '\n';
}

void hicri_func()
{

    int hicri_toplam;
    int hicri_yil;
    int hicri_ay;
    int hicri_gun;

    hicri_toplam = hicri_hesap(gun, ay, yil);

    if (hicri_toplam)
    {

        hicri_yil = hicri_toplam / 10000;

        hicri_ay = (hicri_toplam % 10000) / 100;

        hicri_gun = hicri_toplam % 100;
        
         

        satir_2_data[1] = (hicri_gun / 10) + 48;
        satir_2_data[2] = (hicri_gun % 10) + 48;

        satir_2_data[15] = (hicri_yil / 10) + 48;
        satir_2_data[16] = (hicri_yil % 10) + 48;

        satir_2_data[13] = '1'; // sabit hicri yıl 1000
        satir_2_data[14] = '4'; // sabit hicri yıl 100
        satir_2_data[0] = ' ';

        switch (hicri_ay)
        {
        case 1:
            
            satir_2_data[3] = ' ';
            satir_2_data[4] = 'M';
            satir_2_data[5] = 'U';
            satir_2_data[6] = 'H';
            satir_2_data[7] = 'A';
            satir_2_data[8] = 'R';
            satir_2_data[9] = 'R';
            satir_2_data[10] = 'E';
            satir_2_data[11] = 'M';
            satir_2_data[12] = ' ';

            break;
        case 2:

            satir_2_data[3] = ' ';
            satir_2_data[4] = ' ';
            satir_2_data[5] = 'S';
            satir_2_data[6] = 'A';
            satir_2_data[7] = 'F';
            satir_2_data[8] = 'E';
            satir_2_data[9] = 'R';
            satir_2_data[10] = ' ';
            satir_2_data[11] = ' ';
            satir_2_data[12] = ' ';

            break;
        case 3:

            satir_2_data[3] = ' ';
            satir_2_data[4] = 'R';
            satir_2_data[5] = 'E';
            satir_2_data[6] = '.';
            satir_2_data[7] = 'E';
            satir_2_data[8] = 'V';
            satir_2_data[9] = 'V';
            satir_2_data[10] = 'E';
            satir_2_data[11] = 'L';
            satir_2_data[12] = ' ';
            break;
        case 4:

            satir_2_data[3] = ' ';
            satir_2_data[4] = 'R';
            satir_2_data[5] = 'E';
            satir_2_data[6] = '.';
            satir_2_data[7] = 'A';
            satir_2_data[8] = 'H';
            satir_2_data[9] = 221;
            satir_2_data[10] = 'R';
            satir_2_data[11] = ' ';
            satir_2_data[12] = ' ';

            break;
        case 5:
            satir_2_data[3] = ' ';
            satir_2_data[4] = 'C';
            satir_2_data[5] = 'E';
            satir_2_data[6] = '.';
            satir_2_data[7] = 'E';
            satir_2_data[8] = 'V';
            satir_2_data[9] = 'V';
            satir_2_data[10] = 'E';
            satir_2_data[11] = 'L';
            satir_2_data[12] = ' ';

            break;
        case 6:
            satir_2_data[3] = ' ';
            satir_2_data[4] = ' ';
            satir_2_data[5] = 'C';
            satir_2_data[6] = 'E';
            satir_2_data[7] = '.';
            satir_2_data[8] = 'A';
            satir_2_data[9] = 'H';
            satir_2_data[10] = 221;
            satir_2_data[11] = 'R';
            satir_2_data[12] = ' ';
            break;
        case 7:
            satir_2_data[3] = ' ';
            satir_2_data[4] = ' ';
            satir_2_data[5] = 'R';
            satir_2_data[6] = 'E';
            satir_2_data[7] = 'C';
            satir_2_data[8] = 'E';
            satir_2_data[9] = 'P';
            satir_2_data[10] = ' ';
            satir_2_data[11] = ' ';
            satir_2_data[12] = ' ';

            break;
        case 8:

            satir_2_data[3] = ' ';
            satir_2_data[4] = ' ';
            satir_2_data[5] = 222;
            satir_2_data[6] = 'A';
            satir_2_data[7] = 'B';
            satir_2_data[8] = 'A';
            satir_2_data[9] = 'N';
            satir_2_data[10] = ' ';
            satir_2_data[11] = ' ';
            satir_2_data[12] = ' ';

            break;
        case 9:

            satir_2_data[3] = ' ';
            satir_2_data[4] = 'R';
            satir_2_data[5] = 'A';
            satir_2_data[6] = 'M';
            satir_2_data[7] = 'A';
            satir_2_data[8] = 'Z';
            satir_2_data[9] = 'A';
            satir_2_data[10] = 'N';
            satir_2_data[11] = ' ';
            satir_2_data[12] = ' ';

            break;
        case 10:

            satir_2_data[3] = ' ';
            satir_2_data[4] = ' ';
            satir_2_data[5] = 222;
            satir_2_data[6] = 'E';
            satir_2_data[7] = 'V';
            satir_2_data[8] = 'V';
            satir_2_data[9] = 'A';
            satir_2_data[10] = 'L';
            satir_2_data[11] = ' ';
            satir_2_data[12] = ' ';
            break;
        case 11:

            satir_2_data[3] = ' ';
            satir_2_data[4] = 'Z';
            satir_2_data[5] = 221;
            satir_2_data[6] = 'L';
            satir_2_data[7] = 'K';
            satir_2_data[8] = 'A';
            satir_2_data[9] = 'D';
            satir_2_data[10] = 'E';
            satir_2_data[11] = ' ';
            satir_2_data[12] = ' ';

            break;
        case 12:

            satir_2_data[3] = ' ';
            satir_2_data[4] = 'Z';
            satir_2_data[5] = 221;
            satir_2_data[6] = 'L';
            satir_2_data[7] = 'H';
            satir_2_data[8] = 221;
            satir_2_data[9] = 'C';
            satir_2_data[10] = 'C';
            satir_2_data[11] = 'E';
            satir_2_data[12] = ' ';
            break;
        default:
            break;
        }
    }
    else
    {

        // hicri veri yok

        satir_2_data[0] = ' ';
        satir_2_data[1] = ' ';
        satir_2_data[2] = ' ';
        satir_2_data[3] = ' ';
        satir_2_data[4] = ' ';
        satir_2_data[5] = ' ';
        satir_2_data[6] = ' ';
        satir_2_data[7] = ' ';
        satir_2_data[8] = ' ';
        satir_2_data[9] = ' ';
        satir_2_data[10] = ' ';
        satir_2_data[11] = ' ';
        satir_2_data[12] = ' ';
        satir_2_data[13] = ' ';
        satir_2_data[14] = ' ';
        satir_2_data[15] = ' ';
        satir_2_data[16] = ' ';
    }
}

static void ds1307_task(void *arg)
{

    uint8_t *data_read = (uint8_t *)malloc(SLAVE_DATA_LENGTH);
    uint8_t *p;
    int v_ct;
    int vakit_satir_target;
    int yanson_ct = 0;
    bool tam_vakit = false;
    int sec_ct = 0;

    while (1)
    {

        if (saat_menu == 0)
        {

            sw_i2c_master_start();                                             // Issue start signal
            sw_i2c_master_write_byte((SLAVE_ADDRESS << 1) | I2C_MASTER_WRITE); // yazacak
            sw_i2c_master_write_byte(0);                                       // start adresi girildi
            sw_i2c_master_start();                                             // Issue start signal
            sw_i2c_master_write_byte((SLAVE_ADDRESS << 1) | I2C_MASTER_READ);  // okuyacak
            sw_i2c_master_read(data_read, SLAVE_DATA_LENGTH - 1, ACK);
            sw_i2c_master_stop();
            p = data_read;
            for (int i = 0; i < 7; i++)
            {
                ds1307time[i] = *p;
                p++;
            }

            if (INFO_MAIN)
                ESP_LOGI(TAG_time, "%x.%x.20%x %x:%x:%x", gun, ay, yil, saat, dakika, saniye);

            if (saniye == 0x80)
            {
                write_time(0x00, 0x00, 0x01, 0x01, 0x23);
            }

            if ((gun > 0) && (gun < 255))
            {

                vakit_satir_target = ((((((ay >> 4) * 10) + (ay & 0x0F)) - 1) * 31) + ((((gun >> 4) * 10) + (gun & 0x0F)) - 1)) + 1;

                v_ct = 0;

                while (vakit_satir_target)
                {

                    if (vakit_data[v_ct] == '\n')
                    {
                        vakit_satir_target--;
                    }
                    v_ct++;

                } // burada vakit kordinatını buldu 2 hane ileride
                // misal ilk gün için vakit_data[25] te
                // ertesi günün ilk datası oluyor bu yüzden 25 cıkarıyorum
                // cıkarmadanda olabilirdi daha okunaklı olsun diye

                v_ct = v_ct - 25;

                imsak_dec = ((vakit_data[v_ct] - 48) * 1000) + ((vakit_data[v_ct + 1] - 48) * 100) + ((vakit_data[v_ct + 2] - 48) * 10) + ((vakit_data[v_ct + 3] - 48));
                sabah_dec = ((vakit_data[v_ct + 4] - 48) * 1000) + ((vakit_data[v_ct + 5] - 48) * 100) + ((vakit_data[v_ct + 6] - 48) * 10) + ((vakit_data[v_ct + 7] - 48));
                ogle_dec = ((vakit_data[v_ct + 8] - 48) * 1000) + ((vakit_data[v_ct + 9] - 48) * 100) + ((vakit_data[v_ct + 10] - 48) * 10) + ((vakit_data[v_ct + 11] - 48));
                ikindi_dec = ((vakit_data[v_ct + 12] - 48) * 1000) + ((vakit_data[v_ct + 13] - 48) * 100) + ((vakit_data[v_ct + 14] - 48) * 10) + ((vakit_data[v_ct + 15] - 48));
                aksam_dec = ((vakit_data[v_ct + 16] - 48) * 1000) + ((vakit_data[v_ct + 17] - 48) * 100) + ((vakit_data[v_ct + 18] - 48) * 10) + ((vakit_data[v_ct + 19] - 48));
                yatsi_dec = ((vakit_data[v_ct + 20] - 48) * 1000) + ((vakit_data[v_ct + 21] - 48) * 100) + ((vakit_data[v_ct + 22] - 48) * 10) + ((vakit_data[v_ct + 23] - 48));

                now_dec = ((saat >> 4) * 1000) + ((saat & 0x0F) * 100) + ((dakika >> 4) * 10) + (dakika & 0x0F);

                if (kerahat_bak == 1)
                {

                    kerahat = false;

                    if ((sabah_dec % 100) < 20)
                    {

                        kerahat_sabah = sabah_dec + 40;
                    }
                    else
                    {
                        kerahat_sabah = sabah_dec + 80;
                    }

                    if ((ogle_dec % 100) >= 40)
                    {

                        kerahat_ogle = ogle_dec - 40; //
                    }
                    else
                    {
                        kerahat_ogle = ogle_dec - 80;
                    }

                    if ((aksam_dec % 100) >= 40)
                    {

                        kerahat_aksam = aksam_dec - 40;
                    }
                    else
                    {
                        kerahat_aksam = aksam_dec - 180;
                    }

                    // printf("kerahat_sabah = %d\n",kerahat_sabah);
                    // printf("kerahat_ogle = %d\n",kerahat_ogle);
                    // printf("kerahat_aksam = %d\n",kerahat_aksam);

                    if ((now_dec > sabah_dec) && (now_dec <= kerahat_sabah))
                        kerahat = true;
                    if ((now_dec < ogle_dec) && (now_dec >= kerahat_ogle))
                        kerahat = true;
                    if ((now_dec < aksam_dec) && (now_dec >= kerahat_aksam))
                        kerahat = true;
                    // printf("kerahat = %d\n",kerahat);
                }

                // printf("%d-%d-%d-%d-%d-%d-%d",now_dec,imsak_dec,sabah_dec,ogle_dec,ikindi_dec,aksam_dec,yatsi_dec);

                if ((now_dec == imsak_dec) || (now_dec == sabah_dec) || (now_dec == ogle_dec) || (now_dec == ikindi_dec) || (now_dec == aksam_dec) || (now_dec == yatsi_dec))
                {
                    tam_vakit = true;
                }
                else
                {
                    tam_vakit = false;
                }

                hangi_vakit = 0;
                if (now_dec == imsak_dec)
                    hangi_vakit = 1;
                if (now_dec == sabah_dec)
                    hangi_vakit = 2;
                if (now_dec == ogle_dec)
                    hangi_vakit = 3;
                if (now_dec == ikindi_dec)
                    hangi_vakit = 4;
                if (now_dec == aksam_dec)
                    hangi_vakit = 5;
                if (now_dec == yatsi_dec)
                    hangi_vakit = 6;

                if ((now_dec > yatsi_dec) || (now_dec <= imsak_dec))
                {
                    vakit_now[0] = ' ';
                    vakit_now[1] = 7; // İ
                    vakit_now[2] = 'M';
                    vakit_now[3] = 'S';
                    vakit_now[4] = 'A';
                    vakit_now[5] = 'K';
                    vakit_now[6] = vakit_data[v_ct];
                    vakit_now[7] = vakit_data[v_ct + 1];
                    vakit_now[8] = vakit_data[v_ct + 2];
                    vakit_now[9] = vakit_data[v_ct + 3];
                }
                if ((now_dec > imsak_dec) && (now_dec <= sabah_dec))
                {
                    vakit_now[0] = ' ';
                    vakit_now[1] = 'G'; //
                    vakit_now[2] = 13;
                    vakit_now[3] = 'N';
                    vakit_now[4] = 'E';
                    vakit_now[5] = 11;
                    vakit_now[6] = vakit_data[v_ct + 4];
                    vakit_now[7] = vakit_data[v_ct + 5];
                    vakit_now[8] = vakit_data[v_ct + 6];
                    vakit_now[9] = vakit_data[v_ct + 7];
                }
                if ((now_dec > sabah_dec) && (now_dec <= ogle_dec))
                {

                    vakit_now[0] = ' ';
                    vakit_now[1] = ' '; //
                    vakit_now[2] = 9;   // Ö
                    vakit_now[3] = 5;   // Ğ
                    vakit_now[4] = 'L';
                    vakit_now[5] = 'E';

                    vakit_now[6] = vakit_data[v_ct + 8];
                    vakit_now[7] = vakit_data[v_ct + 9];
                    vakit_now[8] = vakit_data[v_ct + 10];
                    vakit_now[9] = vakit_data[v_ct + 11];
                }
                if ((now_dec > ogle_dec) && (now_dec <= ikindi_dec))
                {
                    vakit_now[0] = 7;   // İ
                    vakit_now[1] = 'K'; // İ
                    vakit_now[2] = 7;   // İ
                    vakit_now[3] = 'N';
                    vakit_now[4] = 'D';
                    vakit_now[5] = 7; // İ
                    vakit_now[6] = vakit_data[v_ct + 12];
                    vakit_now[7] = vakit_data[v_ct + 13];
                    vakit_now[8] = vakit_data[v_ct + 14];
                    vakit_now[9] = vakit_data[v_ct + 15];
                }
                if ((now_dec > ikindi_dec) && (now_dec <= aksam_dec))
                {
                    vakit_now[0] = ' ';
                    vakit_now[1] = 'A'; //
                    vakit_now[2] = 'K';
                    vakit_now[3] = 11; // Ş
                    vakit_now[4] = 'A';
                    vakit_now[5] = 'M';
                    vakit_now[6] = vakit_data[v_ct + 16];
                    vakit_now[7] = vakit_data[v_ct + 17];
                    vakit_now[8] = vakit_data[v_ct + 18];
                    vakit_now[9] = vakit_data[v_ct + 19];
                }
                if ((now_dec > aksam_dec) && (now_dec <= yatsi_dec))
                {
                    vakit_now[0] = ' ';
                    vakit_now[1] = 'Y'; //
                    vakit_now[2] = 'A';
                    vakit_now[3] = 'T';
                    vakit_now[4] = 'S';
                    vakit_now[5] = 'I';
                    vakit_now[6] = vakit_data[v_ct + 20];
                    vakit_now[7] = vakit_data[v_ct + 21];
                    vakit_now[8] = vakit_data[v_ct + 22];
                    vakit_now[9] = vakit_data[v_ct + 23];
                }

                vakit_koordinat = v_ct;

                //----------------------------------------------------------------------//----------------------------------------------------------------------
                //----------------------------------------------------------------------//----------------------------------------------------------------------
                //----------------------------------------------------------------------//----------------------------------------------------------------------

                satir_1_data[3] = ':'; // yan sön yapacak
                satir_1_data[1] = (saat >> 4) + 48;
                satir_1_data[2] = (saat & 0x0F) + 48;
                satir_1_data[4] = (dakika >> 4) + 48;
                satir_1_data[5] = (dakika & 0x0F) + 48;
                satir_1_data[7] = (gun >> 4) + 48;
                satir_1_data[8] = (gun & 0x0F) + 48;
                satir_1_data[10] = (ay >> 4) + 48;
                satir_1_data[11] = (ay & 0x0F) + 48;
                satir_1_data[15] = (yil >> 4) + 48;
                satir_1_data[16] = (yil & 0x0F) + 48;
                //------------------------------------

                if ((kerahat) && (sec_ct > 2))
                {
                    satir_2_data[0] = ' ';
                    satir_2_data[1] = ' ';
                    satir_2_data[2] = 'K';
                    satir_2_data[3] = 'E';
                    satir_2_data[4] = 'R';
                    satir_2_data[5] = 'A';
                    satir_2_data[6] = 'H';
                    satir_2_data[7] = 'A';
                    satir_2_data[8] = 'T';
                    satir_2_data[9] = ' ';
                    satir_2_data[10] = 'V';
                    satir_2_data[11] = 'A';
                    satir_2_data[12] = 'K';
                    satir_2_data[13] = 'T';
                    satir_2_data[14] = 7;
                    satir_2_data[15] = ' ';
                    satir_2_data[16] = ' ';
                }
                else
                {

                    if (ekran_durum != 5)
                    {
                        if (negatif)
                        {
                            satir_2_data[0] = '-';
                        }
                        else
                        {
                            satir_2_data[0] = ' ';
                        }
                        satir_2_data[1] = (sicaklik / 10) + 48;
                        // if (satir_2_data[1] == 48)
                        //     satir_2_data[1] = ' ';
                        satir_2_data[2] = (sicaklik % 10) + 48;

                        satir_2_data[3] = 1; // derece işareti olacak
                        satir_2_data[4] = ' ';
                        satir_2_data[11] = '=';
                        satir_2_data[14] = ':';

                        satir_2_data[5] = vakit_now[0];
                        satir_2_data[6] = vakit_now[1];
                        satir_2_data[7] = vakit_now[2];
                        satir_2_data[8] = vakit_now[3];
                        satir_2_data[9] = vakit_now[4];
                        satir_2_data[10] = vakit_now[5];

                        satir_2_data[12] = vakit_now[6];
                        satir_2_data[13] = vakit_now[7];

                        satir_2_data[15] = vakit_now[8];
                        satir_2_data[16] = vakit_now[9];
                    }
                    else
                    {
                        // 888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
                        hicri_func();

                        if (sec_ct > 2)
                        {
                            im_gun = !im_gun;
                        }

                        // ekran_verisi = veri_buffer;
                        //  888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
                    }
                }
                //------------------------------------

                //---------------------------------
            }
            else
            { // saat bozuk ama derece bak

                if (negatif)
                {
                    satir_2_data[0] = '-';
                }
                else
                {
                    satir_2_data[0] = ' ';
                }

                satir_2_data[1] = (sicaklik / 10) + 48;
                // if (satir_2_data[1] == 48)
                // satir_2_data[1] = ' ';
                satir_2_data[2] = (sicaklik % 10) + 48;

                satir_2_data[3] = 1; // derece işareti olacak
                satir_2_data[4] = ' ';
                satir_2_data[11] = '=';
                satir_2_data[14] = ':';
            }

            for (int i = 0; i < 10; i++)
            {
                vTaskDelay(50 / portTICK_PERIOD_MS);
                if (saat_menu > 0)
                    i = 10; // saat menuye girildi hemen delay bitsin diye
            }
            //----------------------------------------------------------------------//----------------------------------------------------------------------
            //----------------------------------------------------------------------//----------------------------------------------------------------------
            //----------------------------------------------------------------------//----------------------------------------------------------------------
            //----------------------------------------------------------------------//----------------------------------------------------------------------

            // 2. 500 msn lik delay burada yanson işlem leri ve kerahat gösterimi yapılıyor

            satir_1_data[3] = ' '; // yan sön yapacak

            if (tam_vakit)
            {
                if (ekran_durum != 5)
                {
                    satir_2_data[5] = ' ';
                    satir_2_data[6] = ' ';
                    satir_2_data[7] = ' ';
                    satir_2_data[8] = ' ';
                    satir_2_data[9] = ' ';
                    satir_2_data[10] = ' ';
                }
            }

            for (int i = 0; i < 10; i++)
            {

                vTaskDelay(50 / portTICK_PERIOD_MS);
                if (saat_menu > 0) // saat menuye girildi hemen delay bitsin diye
                    i = 10;
            }

            sec_ct++;
            if (sec_ct > 3)
                sec_ct = 0;
            //----------------------------------------------------------------------//----------------------------------------------------------------------
        }

        else // saat_menu > 0
        //----------------------------------------------------------------------//----------------------------------------------------------------------
        //----------------------------------------------------------------------//----------------------------------------------------------------------
        //----------------------------------------------------------------------//----------------------------------------------------------------------
        //----------------------------------------------------------------------//----------------------------------------------------------------------
        //----------------------------------------------------------------------//----------------------------------------------------------------------
        //----------------------------------------------------------------------//----------------------------------------------------------------------
        //----------------------------------------------------------------------//----------------------------------------------------------------------
        { // saat_menu > 0

            if (yanson_ct < 6)
            {
                satir_1_data[3] = ':'; //
                satir_1_data[1] = (saat_w / 10) + 48;
                satir_1_data[2] = (saat_w % 10) + 48;
                satir_1_data[4] = (dakika_w / 10) + 48;
                satir_1_data[5] = (dakika_w % 10) + 48;
                satir_1_data[7] = (gun_w / 10) + 48;
                satir_1_data[8] = (gun_w % 10) + 48;
                satir_1_data[10] = (ay_w / 10) + 48;
                satir_1_data[11] = (ay_w % 10) + 48;
                satir_1_data[15] = (yil_w / 10) + 48;
                satir_1_data[16] = (yil_w % 10) + 48;
            }
            else
            {
                if (saat_menu == 1)
                {
                    satir_1_data[1] = ' ';
                    satir_1_data[2] = ' ';
                }

                if (saat_menu == 2)
                {
                    satir_1_data[4] = ' ';
                    satir_1_data[5] = ' ';
                }
                if (saat_menu == 3)
                {
                    satir_1_data[7] = ' ';
                    satir_1_data[8] = ' ';
                }
                if (saat_menu == 4)
                {
                    satir_1_data[10] = ' ';
                    satir_1_data[11] = ' ';
                }
                if (saat_menu == 5)
                {
                    satir_1_data[15] = ' ';
                    satir_1_data[16] = ' ';
                }
            }

            yanson_ct++;
            if (yanson_ct > 7)
                yanson_ct = 0;
            vTaskDelay(50 / portTICK_PERIOD_MS);

            if (saat_yazacak)
            {

                // printf("%d", saat_w);
                saat_w = BCDConversion(saat_w);
                dakika_w = BCDConversion(dakika_w);
                ay_w = BCDConversion(ay_w);
                gun_w = BCDConversion(gun_w);
                yil_w = BCDConversion(yil_w);

                // printf("%d", saat_w);
                write_time(dakika_w, saat_w, gun_w, ay_w, yil_w);
                saat_menu = 0;
                saat_yazacak = 0;
            }
        }
    }
}

static void ds18b20_task(void *arg)
{

    ds18x20_addr_t addrs[MAX_SENSORS];
    float temps[MAX_SENSORS];
    size_t sensor_count = 0;

    gpio_set_pull_mode(SENSOR_GPIO, GPIO_PULLUP_ONLY);

    esp_err_t res;
    while (1)
    {
        // Every RESCAN_INTERVAL samples, check to see if the sensors connected
        // to our bus have changed.+

        vTaskDelay(1000 / portTICK_PERIOD_MS);

        if (DEBUG_MAIN)
            ESP_LOGI(TAG_temp, "tekrar!");

        res = ds18x20_scan_devices(SENSOR_GPIO, addrs, MAX_SENSORS, &sensor_count);

        if (res != ESP_OK)
        {
            if (DEBUG_MAIN)
                ESP_LOGE(TAG_temp, "Sensors scan error %d (%s)", res, esp_err_to_name(res));
            continue;
        }

        if (!sensor_count)
        {
            if (DEBUG_MAIN)
                ESP_LOGW(TAG_temp, "No sensors detected!");
            continue;
        }

        if (DEBUG_MAIN)
            ESP_LOGI(TAG_temp, "%d sensors detected", sensor_count);

        // If there were more sensors found than we have space to handle,
        // just report the first MAX_SENSORS..
        if (sensor_count > MAX_SENSORS)
            sensor_count = MAX_SENSORS;

        // Do a number of temperature samples, and print the results.
        for (int i = 0; i < RESCAN_INTERVAL; i++)
        {
            if (DEBUG_MAIN)
                ESP_LOGI(TAG_temp, "Measuring...");

            res = ds18x20_measure_and_read_multi(SENSOR_GPIO, addrs, sensor_count, temps);
            if (res != ESP_OK)
            {
                if (DEBUG_MAIN)
                    ESP_LOGE(TAG_temp, "Sensors read error %d (%s)", res, esp_err_to_name(res));
                continue;
            }

            for (int j = 0; j < sensor_count; j++)
            {
                float temp_c = temps[j];
                float temp_f = (temp_c * 1.8) + 32;
                char *sdurum;

                sicaklik = (int)temp_c;


                

                

                if(sicaklik<0){
                    sicaklik = sicaklik * (-1);
                    sdurum="negatif";
                    negatif=true;
                }else{
                    sdurum="pozitif";
                    negatif=false;
                }
                // Float is used in printf(). You need non-default configuration in
                // sdkconfig for ESP8266, which is enabled by default for this
                // example. See sdkconfig.defaults.esp8266

                if (INFO_MAIN)
                    ESP_LOGI(TAG_temp, "temp_c:%f - temp_f:%f durum=%s",
                             temp_c, temp_f,sdurum);

                // printf("%d", sicaklik);
            }

            vTaskDelay(1000 / portTICK_PERIOD_MS);
        }
    }
}

static void nec_ir_task(void *arg)
{

    rmt_config_t rmt_rx_config = RMT_DEFAULT_CONFIG_RX(27, example_rx_channel); // PIN 27 ye ayarlandı
    rmt_config(&rmt_rx_config);
    rmt_driver_install(example_rx_channel, 1000, 0);
    ir_parser_config_t ir_parser_config = IR_PARSER_DEFAULT_CONFIG((ir_dev_t)example_rx_channel);
    ir_parser_config.flags |= IR_TOOLS_FLAGS_PROTO_EXT; // Using extended IR protocols (both NEC and RC5 have extended version)
    ir_parser_t *ir_parser = NULL;

    ir_parser = ir_parser_rmt_new_nec(&ir_parser_config);

    // get RMT RX ringbuffer
    rmt_get_ringbuf_handle(example_rx_channel, &rb);
    assert(rb != NULL);
    // Start receive
    rmt_rx_start(example_rx_channel, true);
    while (1)
    {
        items = (rmt_item32_t *)xRingbufferReceive(rb, &lengthx, portMAX_DELAY);
        if (items)
        {
            lengthx /= 4; // one RMT = 4 Bytes
            if (ir_parser->input(ir_parser, items, lengthx) == ESP_OK)
            {
                if (ir_parser->get_scan_code(ir_parser, &addrx, &cmd, &repeat) == ESP_OK)
                {

                    if (INFO_MAIN)
                    {

                        // ESP_LOGI(TAG_ir, "Scan Code   --- addr:");
                        // ESP_LOGI(TAG_ir, "Scan Code %s --- addr: 0x%04x cmd: 0x%08x", repeat ? "(repeat)" : "", addrx, cmd);

                        if (!repeat)
                        {
                            ir_cmd = cmd;
                            ir_gelen = 1;
                        }
                    }
                }
            }

            // after parsing the data, return spaces to ringbuffer.
            vRingbufferReturnItem(rb, (void *)items);
        }
    }
    ir_parser->del(ir_parser);
    rmt_driver_uninstall(example_rx_channel);
    vTaskDelete(NULL);
}

static void usb_task(void *pvParameter)
{

    int ret_val;

    while (1)
    {

        ret_val = usb_bellek_check();

        if (!ret_val || ret_val == 3)

        {
            tarama_kapat();
            esp_restart();
        }

        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }

    // while (usb_bellek_check()!=2)
    // {
    //     vTaskDelay(1000 / portTICK_PERIOD_MS);
    // }
    tarama_kapat();
    esp_restart();

    //     }

    //     vTaskDelay(2000 / portTICK_PERIOD_MS);
    // }
}

static void tarama_task(void *arg)
{

    while (1)
    {
        hatasay++;
        if (hatasay > 250)
        {
            hatasay = 0;
            if (INFO_MAIN)
                ESP_LOGI("tarama", "geldi--------------------------------------------");
        }

        ekran_p10(ekran_verisi, satir1_verisi, satir2_verisi, parlaklik_seviye, ekran_durum);
    }
}

void start_usb()
{

    uint8_t geri_donus;

    geri_donus = usb_bellek_check();

    if (!geri_donus)
    {
        char *vakitler;
        char *mesajlar;

        ekran_verisi = "USB AYGITI\nOKUNUYOR\nLUTFEN BEKLEYiN\n\n\n";

        vakitler = get_vakit();
        mesajlar = get_mesaj();

        if (vakitler != NULL)
        {

            ekran_verisi = "VAKiTLER\nYUKLENiYOR\nLUTFEN BEKLEYiN\n\n\n";

            vTaskDelay(2000 / portTICK_PERIOD_MS);

            if (SPIFFS_writex("/spiffs/VAKIT.MSJ", vakitler))
            {
                ekran_verisi = "VAKiTLER\nYUKLENDi\nLUTFEN BEKLEYiN\n\n\n";
            }
            else
            {
                ekran_verisi = "VAKiT\nYUKLEME HATASI\n\n\n\n";
            }
            vTaskDelay(2000 / portTICK_PERIOD_MS);
        }

        if (mesajlar != NULL)
        {

            ekran_verisi = "MESAJLAR\nYUKLENiYOR\nLUTFEN BEKLEYiN\n\n\n";

            vTaskDelay(2000 / portTICK_PERIOD_MS);

            if (SPIFFS_writex("/spiffs/MESAJ.MSJ", mesajlar))
            {
                ekran_verisi = "MESAJLAR\nYUKLENDi\nLUTFEN BEKLEYiN\n\n\n";
            }
            else
            {
                ekran_verisi = "MESAJ\nYUKLEME HATASI\n\n\n\n";
            }
            vTaskDelay(2000 / portTICK_PERIOD_MS);
        }

        // dosya bulunamadı
        if ((mesajlar == NULL) && (vakitler == NULL))
        {
            ekran_verisi = "DOSYA BULUNAMADI\n\n\n\n\n";
            vTaskDelay(4000 / portTICK_PERIOD_MS);
        }

        free(vakitler);
        free(mesajlar);

        ekran_verisi = "USB AYGITI CIKARIN\n\n\n\n\n";

        while (ch376_host_init())
            vTaskDelay(1000 / portTICK_PERIOD_MS);

        ekran_verisi = "\n\n\n\n\n";
        tarama_kapat();
        esp_restart();
    }
    else
    {

        if (geri_donus != 2)
        {
            if (geri_donus == 1)
                ekran_verisi = "CH376 HATA\n\n\n\n\n";
            if (geri_donus == 3)
                ekran_verisi = "USB AYGIT HATASI\n\n\n\n\n";
            vTaskDelay(5000 / portTICK_PERIOD_MS);

            if (geri_donus == 3)
            {
                ekran_verisi = "USB AYGITI CIKARIN\n\n\n\n\n";
                while (ch376_host_init())
                    vTaskDelay(1000 / portTICK_PERIOD_MS);
                ekran_verisi = "\n\n\n\n\n";
                tarama_kapat();
                esp_restart();
            }
        }
    }
}

void SPIFFS_readx(char *file_name, int sira)
{

    ESP_LOGI("SPIFFS", "Reading file");
    FILE *textfile = fopen(file_name, "r");
    if (textfile == NULL)
    {
        ESP_LOGE("SPIFFS", "Failed to open file for reading");
        // vakit dosyası açılamadı
    }

    long numbytes;

    fseek(textfile, 0L, SEEK_END);
    numbytes = ftell(textfile);
    fseek(textfile, 0L, SEEK_SET);

    if (sira == 1)
    {
        // if (mesaj_data == NULL)
        // if (mesaj_data[0] == '\0')
        // {
        //     mesaj_data[0] = '-';
        //     mesaj_data[1] = '\n';
        //     mesaj_data[2] = '\n';
        //     mesaj_data[3] = '\n';
        //     mesaj_data[4] = '\n';

        //     mesaj_data[5] = '\n';
        //     mesaj_data[6] = '\0';
        //     mesaj_len = 6;
        // }
        // else
        // {
        //     mesaj_len = numbytes;
        //     fread(mesaj_data, sizeof(char), numbytes, textfile);
        // }
            mesaj_len = numbytes;
            fread(mesaj_data, sizeof(char), numbytes, textfile);

        //ESP_LOGI(TAG_temp, "mesaj_data : %s\n", mesaj_data);
        


    }

    if (sira == 2)
    {

        // // if (ayet_data == NULL)
        // if (ayet_data[0] == '\0')
        // {
        //     ayet_data[0] = '-';
        //     ayet_data[1] = '\n';
        //     ayet_data[2] = '\n';
        //     ayet_data[3] = '\n';
        //     ayet_data[4] = '\n';
        //     ayet_data[5] = '\n';
        //     ayet_data[6] = '\0';
        //     ayet_len = 6;
        // }
        // else
        // {
        //     ayet_len = numbytes;
        //     fread(ayet_data, sizeof(char), numbytes, textfile);
        // }

            ayet_len = numbytes;
            fread(ayet_data, sizeof(char), numbytes, textfile);

    }

    if (sira == 3)
    {
        // if (hadis_data[0] == '\0')
        // // if (hadis_data == NULL)
        // {
        //     hadis_data[0] = '-';
        //     hadis_data[1] = '\n';
        //     hadis_data[2] = '\n';
        //     hadis_data[3] = '\n';
        //     hadis_data[4] = '\n';

        //     hadis_data[5] = '\n';
        //     hadis_data[6] = '\0';
        //     hadis_len = 6;
        // }
        // else
        // {
        //     hadis_len = numbytes;
        //     fread(hadis_data, sizeof(char), numbytes, textfile);
        // }
        hadis_len = numbytes;
        fread(hadis_data, sizeof(char), numbytes, textfile);
    }
    if (sira == 4)
    {

        // // if (esma_data == NULL)
        // if (esma_data[0] == '\0')
        // {
        //     esma_data[0] = '-';
        //     esma_data[1] = '\n';
        //     esma_data[2] = '\n';
        //     esma_data[3] = '\n';
        //     esma_data[4] = '\n';

        //     esma_data[5] = '\n';
        //     esma_len = 6;
        // }
        // else
        // {
        //     esma_len = numbytes;
        //     fread(esma_data, sizeof(char), numbytes, textfile);
        // }
        esma_len = numbytes;
        fread(esma_data, sizeof(char), numbytes, textfile);
    }

    if (sira == 5)
    {
        // // if (vakit_data == NULL)
        // if (vakit_data[0] == '\0')
        // {
        //     vakit_len = 0;
        // }
        // else
        // {
        //     vakit_len = numbytes;
        //     fread(vakit_data, sizeof(char), numbytes, textfile);
        // }
        vakit_len = numbytes;
        fread(vakit_data, sizeof(char), numbytes, textfile);
    }

    fclose(textfile);
}

void read_all_data()
{

    SPIFFS_readx("/spiffs/MESAJ.MSJ", 1);
    SPIFFS_readx("/spiffs/AYET.MSJ", 2);
    SPIFFS_readx("/spiffs/HADIS.MSJ", 3);
    SPIFFS_readx("/spiffs/ESMA.MSJ", 4);
    SPIFFS_readx("/spiffs/VAKIT.MSJ", 5);

    for (int i = 0; i < esma_len; i++)
    {
        if (esma_data[i] == '\n')
            esma_lines++;
    }
    for (int i = 0; i < ayet_len; i++)
    {
        if (ayet_data[i] == '\n')
            ayet_lines++;
    }
    for (int i = 0; i < hadis_len; i++)
    {
        if (hadis_data[i] == '\n')
            hadis_lines++;
    }
    for (int i = 0; i < mesaj_len; i++)
    {
        if (mesaj_data[i] == '\n')
            mesaj_lines++;
    }

    esma_data[esma_len] = '\0';
    ayet_data[ayet_len] = '\0';
    hadis_data[hadis_len] = '\0';
    mesaj_data[mesaj_len] = '\0';
    vakit_data[vakit_len] = '\0';

    divider = 5;

    mesaj_pages = mesaj_lines / divider;
    if ((mesaj_lines % divider) > 0)
        mesaj_pages++;

    ayet_pages = ayet_lines / divider;
    if ((ayet_lines % divider) > 0)
        ayet_pages++;

    hadis_pages = hadis_lines / divider;
    if ((hadis_lines % divider) > 0)
        hadis_pages++;

    esma_pages = esma_lines / divider;
    if ((esma_lines % divider) > 0)
        esma_pages++;
}

int eeprom_init()
{
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }

    return err;
}

void eeprom_oku(char *kelime, int kayit_no)
{
    //  kayit_no --hangisi kaydedilecek ekran_durum mu sure mi animasyon mu
    esp_err_t err;

    nvs_handle_t my_handle;
    err = nvs_open("storage", NVS_READWRITE, &my_handle);
    if (err != ESP_OK)
    {
        printf("Error (%s) opening NVS handle!\n", esp_err_to_name(err));
    }
    else
    {

        if (kayit_no == 1)
            err = nvs_get_i32(my_handle, kelime, &ekran_durum);
        if (kayit_no == 2)
            err = nvs_get_i32(my_handle, kelime, &ekran_sure_sn);
        if (kayit_no == 3)
            err = nvs_get_i32(my_handle, kelime, &parlaklik_seviye);
        if (kayit_no == 4)
            err = nvs_get_i32(my_handle, kelime, &kerahat_bak);
        if (kayit_no == 5)
            err = nvs_get_i32(my_handle, kelime, &aravakit_bak);
        switch (err)
        {
        case ESP_OK:
            // printf("Done\n");
            break;
        case ESP_ERR_NVS_NOT_FOUND:

            if (kayit_no == 1)
                nvs_set_i32(my_handle, kelime, 1); // ekran durum default 1
            if (kayit_no == 2)
                nvs_set_i32(my_handle, kelime, 5); // ekran sure  default 5
            if (kayit_no == 3)
                nvs_set_i32(my_handle, kelime, 5); // animasyon   default 5
            if (kayit_no == 4)
                nvs_set_i32(my_handle, kelime, 1); // animasyon   default 5
            if (kayit_no == 5)
                nvs_set_i32(my_handle, kelime, 1); // aravakit   default 0

            nvs_commit(my_handle);

            break;
        default:
            break;
        }

        nvs_close(my_handle);
    }
}

void eeprom_yaz(char *kelime, int kayit_no)
{
    nvs_handle_t my_handle;
    nvs_open("storage", NVS_READWRITE, &my_handle);

    if (kayit_no == 1)
        nvs_set_i32(my_handle, kelime, ekran_durum);
    if (kayit_no == 2)
        nvs_set_i32(my_handle, kelime, ekran_sure_sn); // ekran sure  default 5
    if (kayit_no == 3)
        nvs_set_i32(my_handle, kelime, parlaklik_seviye); // animasyon   default 5
    if (kayit_no == 4)
        nvs_set_i32(my_handle, kelime, kerahat_bak); // animasyon   default 5
    if (kayit_no == 5)
        nvs_set_i32(my_handle, kelime, aravakit_bak); // animasyon   default 5

    nvs_commit(my_handle);
    nvs_close(my_handle);
}

void ekran_durum_bak()
{

    if (ekran_durum == 1)
    {
        for (int i = 0; i < 10000; i++)
            ortak_data[i] = mesaj_data[i];
        son_sayfa = mesaj_pages;
    }

    if (ekran_durum == 2)
    {

        for (int i = 0; i < 10000; i++)
            ortak_data[i] = ayet_data[i];
        son_sayfa = ayet_pages;
    }
    if (ekran_durum == 3)
    {

        for (int i = 0; i < 10000; i++)
            ortak_data[i] = hadis_data[i];
        son_sayfa = hadis_pages;
    }
    if (ekran_durum == 4)
    {
        for (int i = 0; i < 10000; i++)
            ortak_data[i] = esma_data[i];
        son_sayfa = esma_pages;
    }

    if (ekran_durum == 5)
    {
        vakitmatik_mode(vakit_koordinat, im_gun);
    }

    durum_func();
}

void ayar_ekrana_cevir()
{

    if (ayar_geldi == 1)
    {
        if (ekran_sure_sn < 10)
        {
            sure_buffer[14] = ' ';
            sure_buffer[15] = 48 + ekran_sure_sn;
        }
        else
        {

            sure_buffer[14] = 48 + (ekran_sure_sn / 10);
            sure_buffer[15] = 48 + (ekran_sure_sn % 10);
        }

        ekran_verisi = sure_buffer;
    }
    if (ayar_geldi == 2)
    {

        parlaklik_buffer[14] = ' ';
        parlaklik_buffer[15] = 48 + parlaklik_seviye;

        ekran_verisi = parlaklik_buffer;
    }
    if (ayar_geldi == 3)
    {
        if (kerahat_bak == true)
        {

            kerahat_buffer[10] = ' ';
            kerahat_buffer[11] = ' ';
            kerahat_buffer[12] = 'A';
            kerahat_buffer[13] = 3;
            kerahat_buffer[14] = 'I';
            kerahat_buffer[15] = 'K';
        }
        else
        {
            kerahat_buffer[10] = 'K';
            kerahat_buffer[11] = 'A';
            kerahat_buffer[12] = 'P';
            kerahat_buffer[13] = 'A';
            kerahat_buffer[14] = 'L';
            kerahat_buffer[15] = 'I';
        }
        ekran_verisi = kerahat_buffer;
    }
    if (ayar_geldi == 4)
    {
        if (aravakit_bak == true)
        {

            aravakit_buffer[10] = ' ';
            aravakit_buffer[11] = ' ';
            aravakit_buffer[12] = 'A';
            aravakit_buffer[13] = 3;
            aravakit_buffer[14] = 'I';
            aravakit_buffer[15] = 'K';
        }
        else
        {
            aravakit_buffer[10] = 'K';
            aravakit_buffer[11] = 'A';
            aravakit_buffer[12] = 'P';
            aravakit_buffer[13] = 'A';
            aravakit_buffer[14] = 'L';
            aravakit_buffer[15] = 'I';
        }
        ekran_verisi = aravakit_buffer;
    }

    if (ayar_geldi == 5)
    {
        ekran_verisi = x_mesaj_buffer;
    }
    if (ayar_geldi == 6)
    {
        ekran_verisi = x_ayet_buffer;
    }
    if (ayar_geldi == 7)
    {
        ekran_verisi = x_hadis_buffer;
    }
    if (ayar_geldi == 8)
    {
        ekran_verisi = x_esma_buffer;
    }
    if (ayar_geldi == 9)
    {
        ekran_verisi = x_vakitmatik_buffer;

        son_sayfa = 1;
    }
}

void ayar_geldi_func()
{

    // bu kısımda ekrana ayar_ekrana_cevir çağrılarak girilen ayar yazılıyor
    // for dongusu içerisinde bir bekleme var ki tekrar ayar girilirse
    // ekranda direk görebilelim bu fonksiyon bu amacla
    for (int tekrar = 0; tekrar < 100; tekrar++)
    {
        ayar_ekrana_cevir();
        vTaskDelay((ayar_sure_sn * 10) / portTICK_PERIOD_MS); // sayfa bekleme süresi bolundu arada işlem gelirse diye
        if (parlaklik_seviye_reg != parlaklik_seviye)
        {
            parlaklik_seviye_reg = parlaklik_seviye;
            tekrar = 0;
        }
        if (ekran_sure_sn_reg != ekran_sure_sn)
        {
            ekran_sure_sn_reg = ekran_sure_sn;
            tekrar = 0;
        }
        if (kerahat_bak_reg != kerahat_bak)
        {
            kerahat_bak_reg = kerahat_bak;
            tekrar = 0;
        }
        if (aravakit_bak_reg != aravakit_bak)
        {
            aravakit_bak_reg = aravakit_bak;
            tekrar = 0;
        }
        if ((ekran_durum_reg != ekran_durum) && (ayar_geldi > 4))
        {
            ekran_durum_reg = ekran_durum;
            tekrar = 0;
        }
    }

    if (ayar_geldi == 1)
        eeprom_yaz("sure", 2);
    if (ayar_geldi == 2)
        eeprom_yaz("anime", 3);
    if (ayar_geldi == 3)
        eeprom_yaz("kerahat", 4);
    if (ayar_geldi == 4)
        eeprom_yaz("vakitler", 5);
    ayar_geldi = 0;
}

static void kontrol(void *arg)
{

    int ir_delay_offset = 0;

    while (1)
    {

        if (ir_gelen)
        {

            // ESP_LOGI("TAG_ir", "addr: 0x%04x cmd: 0x%08x",addrx, cmd);
            if (INFO_MAIN)
                ESP_LOGI(TAG_ir, "%04X", (unsigned int)(ir_cmd & 0xFFFF));
            if (ir_cmd == 0xff00)
                ir_cmd = 0xe31c;
            if (ir_cmd == 0xfe01)
                ir_cmd = 0xeb14;
            if (ir_cmd == 0xfa05)
                ir_cmd = 0xfc03;
            if (ir_cmd == 0xf708)
                ir_cmd = 0xe51a;
            if (ir_cmd == 0xf807)
                ir_cmd = 0xf10e;
            if (ir_cmd == 0xf906)
                ir_cmd = 0xfd02;
            if (ir_cmd == 0xd926)
                ir_cmd = 0xa45b;
            if (ir_cmd == 0xd827)
                ir_cmd = 0xb44b;
            if ((ir_cmd == 0xe31c) && (ir_delay_offset == 0))
            {

                ir_delay_offset = ir_delay;

                if (saat_menu == 0)
                {

                    saat_w = ((saat >> 4) * 10) + (saat & 0x0F);
                    dakika_w = ((dakika >> 4) * 10) + (dakika & 0x0F);
                    gun_w = ((gun >> 4) * 10) + (gun & 0x0F);
                    ay_w = ((ay >> 4) * 10) + (ay & 0x0F);
                    yil_w = ((yil >> 4) * 10) + (yil & 0x0F);
                }

                saat_menu++;
                if (saat_menu > 5)
                {
                    // saat_menu = 0;
                    saat_yazacak = 1;
                }
            }

            if (saat_menu > 0)
            {

                if (((ir_cmd == 0xfc03) || (ir_cmd == 0xe51a)) && (ir_delay_offset == 0)) // arttır
                {
                    ir_delay_offset = ir_delay;

                    if (saat_menu == 1)
                    {
                        if (saat_w < 23)
                        {
                            saat_w++;
                        }
                        else
                        {
                            saat_w = 0;
                        }
                    }
                    if (saat_menu == 2)
                    {
                        if (dakika_w < 59)
                        {
                            dakika_w++;
                        }
                        else
                        {
                            dakika_w = 0;
                        }
                    }
                    if (saat_menu == 3)
                    {
                        if (gun_w < 31)
                        {
                            gun_w++;
                        }
                        else
                        {
                            gun_w = 1;
                        }
                    }
                    if (saat_menu == 4)
                    {
                        if (ay_w < 12)
                        {
                            ay_w++;
                        }
                        else
                        {
                            ay_w = 1;
                        }
                    }
                    if (saat_menu == 5)
                    {
                        if (yil_w < 99)
                        {
                            yil_w++;
                        }
                        else
                        {
                            yil_w = 23;
                        }
                    }
                }
                if (((ir_cmd == 0xfd02) || (ir_cmd == 0xf10e)) && (ir_delay_offset == 0)) // azalt
                {
                    ir_delay_offset = ir_delay;

                    if (saat_menu == 1)
                    {
                        if (saat_w > 0)
                        {
                            saat_w--;
                        }
                        else
                        {
                            saat_w = 23;
                        }
                    }
                    if (saat_menu == 2)
                    {
                        if (dakika_w > 0)
                        {
                            dakika_w--;
                        }
                        else
                        {
                            dakika_w = 59;
                        }
                    }
                    if (saat_menu == 3)
                    {
                        if (gun_w > 1)
                        {
                            gun_w--;
                        }
                        else
                        {
                            gun_w = 31;
                        }
                    }
                    if (saat_menu == 4)
                    {
                        if (ay_w > 1)
                        {
                            ay_w--;
                        }
                        else
                        {
                            ay_w = 12;
                        }
                    }
                    if (saat_menu == 5)
                    {
                        if (yil_w > 23)
                        {
                            yil_w--;
                        }
                        else
                        {
                            yil_w = 99;
                        }
                    }
                }
            }
            else
            {

                if ((ir_cmd == 0xb44b) && (ir_delay_offset == 0)) // mavi tus
                {
                    ir_delay_offset = ir_delay;

                    if (aravakit_bak == 1)
                    {
                        aravakit_bak = 0;
                        ekran_durum = ekran_durum_reg;
                    }
                    else
                    {
                        aravakit_bak = 1;
                    }

                    ayar_geldi = 4;

                    // eeprom_yaz("sure", 2);
                    degisim = 1;
                }

                // hicri kontol için ok tusu

                if ((ir_cmd == 0xF807) && (ir_delay_offset == 0))
                {
                    ir_delay_offset = ir_delay;
                    sayfa++;

                    if (sayfa > son_sayfa)
                        sayfa = 1;
                }

                // saat_w = ((saat >> 4) * 10) + (saat & 0x0F);
                // dakika_w = ((dakika >> 4) * 10) + (dakika & 0x0F);
                // gun_w = ((gun >> 4) * 10) + (gun & 0x0F);
                // ay_w = ((ay >> 4) * 10) + (ay & 0x0F);
                // yil_w = ((yil >> 4) * 10) + (yil & 0x0F);

                // if (gun_w == 1)
                // {
                //     gun_w = 31;
                // }
                // else
                // {
                //     gun_w = 1;
                //     ay_w++;
                //     if (ay_w > 12)
                //         ay_w = 1;
                // }

                // saat_menu = 6;
                // saat_yazacak = 1;
                //}

                if ((ir_cmd == 0xeb14) && (ir_delay_offset == 0))
                {
                    ir_delay_offset = ir_delay;
                    sayfa = 1;
                    ekran_durum++;
                    if (ekran_durum > 5)
                        ekran_durum = 1;
                    eeprom_yaz("durum", 1);
                    degisim = 1;

                    ayar_geldi = ekran_durum + 4; // ilk 4 dolu sonrası ekrna durumları ıcın
                }
                if ((ir_cmd == 0xe51a) && (ir_delay_offset == 0))
                {
                    ir_delay_offset = ir_delay;

                    if (parlaklik_seviye < parlaklik_max)
                        parlaklik_seviye++;

                    ayar_geldi = 2;

                    // eeprom_yaz("anime", 3);
                    degisim = 1;
                }
                if ((ir_cmd == 0xf10e) && (ir_delay_offset == 0))
                {
                    ir_delay_offset = ir_delay;

                    if (parlaklik_seviye > 1)
                    {
                        parlaklik_seviye--;
                    }

                    ayar_geldi = 2;

                    // eeprom_yaz("anime", 3);
                    degisim = 1;
                }
                if ((ir_cmd == 0xfc03) && (ir_delay_offset == 0))
                {
                    ir_delay_offset = ir_delay;

                    if (ekran_sure_sn < ekran_sure_max)
                        ekran_sure_sn++;

                    ayar_geldi = 1;

                    // eeprom_yaz("sure", 2);
                    degisim = 1;
                }
                if ((ir_cmd == 0xfd02) && (ir_delay_offset == 0))
                {
                    ir_delay_offset = ir_delay;

                    if (ekran_sure_sn > ekran_sure_min)
                        ekran_sure_sn--;

                    ayar_geldi = 1;

                    // eeprom_yaz("sure", 2);
                    degisim = 1;
                }
                // if ((ir_cmd == 0xb04f) && (ir_delay_offset == 0)) // kırmızı text tusuydu
                if ((ir_cmd == 0xa45b) && (ir_delay_offset == 0)) // sarı tus oldu
                {
                    ir_delay_offset = ir_delay;

                    if (kerahat_bak == 1)
                    {
                        kerahat_bak = 0;
                        kerahat = false;
                    }
                    else
                    {
                        kerahat_bak = 1;
                    }

                    ayar_geldi = 3;

                    // eeprom_yaz("sure", 2);
                    degisim = 1;
                }
            }

            ir_gelen = 0;
        }

        vTaskDelay(50 / portTICK_PERIOD_MS);
        if (ir_delay_offset > 0)
            ir_delay_offset--;
    }
}

static void timerr(void *arg)
{

    while (1)
    {
        sec_bool = !sec_bool;
        vTaskDelay(250 / portTICK_PERIOD_MS);
    }
}

void ilk2_satir_ayarla()
{
    satir_1_data[3] = ':'; // yan sön yapacak
    satir_1_data[6] = ' '; //
    satir_1_data[9] = '/';
    satir_1_data[12] = '/';
    satir_1_data[13] = '2';
    satir_1_data[14] = '0';

    satir_2_data[3] = 1; // derece işareti olacak
    satir_2_data[4] = ' ';
    satir_2_data[11] = '=';
    satir_2_data[14] = ':';

    satir_1_data[17] = '\0';
    satir_2_data[17] = '\0';


    mesaj_data[0] = '-';
    mesaj_data[1] = '\n';
    mesaj_data[2] = '\n';
    mesaj_data[3] = '\n';
    mesaj_data[4] = '\n';

    mesaj_data[5] = '\n';
    mesaj_data[6] = '\0';
    mesaj_len = 6;

    ayet_data[0] = '-';
    ayet_data[1] = '\n';
    ayet_data[2] = '\n';
    ayet_data[3] = '\n';
    ayet_data[4] = '\n';
    ayet_data[5] = '\n';
    ayet_data[6] = '\0';
    ayet_len = 6;

    hadis_data[0] = '-';
    hadis_data[1] = '\n';
    hadis_data[2] = '\n';
    hadis_data[3] = '\n';
    hadis_data[4] = '\n';

    hadis_data[5] = '\n';
    hadis_data[6] = '\0';
    hadis_len = 6;

    esma_data[0] = '-';
    esma_data[1] = '\n';
    esma_data[2] = '\n';
    esma_data[3] = '\n';
    esma_data[4] = '\n';

    esma_data[5] = '\n';
    esma_len = 6;


    vakit_len = 0;

    // veri_buffer[0] = '\n';
    // veri_buffer[1] = '\n';
    // veri_buffer[2] = '\n';
    // veri_buffer[3] = '\n';
    // veri_buffer[4] = '\n';
    // veri_buffer[5] = '\0';
    // son_sayfa = 1;
}

void app_main(void)
{

    uart_init();

    ekran_gpio_init();

    eeprom_init();

    eeprom_oku("durum", 1);    // ekran durum okur
    eeprom_oku("sure", 2);     // ekran sure  okur
    eeprom_oku("anime", 3);    //       anime okur
    eeprom_oku("kerahat", 4);  //       kerahat okur
    eeprom_oku("vakitler", 5); //       vakitler arada okur

    ekran_durum_reg = ekran_durum;
    parlaklik_seviye_reg = parlaklik_seviye;
    ekran_sure_sn_reg = ekran_sure_sn;
    kerahat_bak_reg = kerahat_bak;
    aravakit_bak_reg = aravakit_bak;

    SPIFFS_init();

    ilk2_satir_ayarla();

    satir1_verisi = satir_1_data;
    satir2_verisi = satir_2_data;

    xTaskCreatePinnedToCore(tarama_task, "tarama_task", 8192, NULL, 1, NULL, 1);

    start_usb();

    read_all_data();
    SPIFFS_deinit();

    ESP_ERROR_CHECK(sw_i2c_init(25, 33));

    xTaskCreatePinnedToCore(nec_ir_task, "ir_rx_task", 2048, NULL, 1, NULL, 0);

    xTaskCreatePinnedToCore(usb_task, "usb_task", 2048, NULL, 1, NULL, 0);

    xTaskCreatePinnedToCore(ds1307_task, "ds1307_task", 2048, NULL, 1, NULL, 0);

    xTaskCreatePinnedToCore(ds18b20_task, "ds18b20_task", 2048, NULL, 1, NULL, 0);

    xTaskCreatePinnedToCore(kontrol, "kontrol", 2048, NULL, 1, NULL, 0);

    xTaskCreatePinnedToCore(timerr, "timerr", 2048, NULL, 1, NULL, 0);

    vTaskDelay(50 / portTICK_PERIOD_MS);

    while (1)
    {

        ekran_durum_bak(); // AYET-HADIS-MESAJ-ESMA -  datası çekilir ekran_durum değişkenine göre vakitmatik modundaysa girmez

        ekran_verisi = veri_buffer; // veri ekan verisi degiskeninde

        // if (ekran_durum != 5) // vakitmatik modunda sayfa bekleme süresi yok(iptal muhtemelen)
        // {
        for (int tekrar = 0; tekrar < 100; tekrar++)
        {

            vTaskDelay((ekran_sure_sn * 10) / portTICK_PERIOD_MS); // sayfa bekleme süresi bolundu arada işlem gelirse diye
            if (degisim)
                tekrar = 100;
        }
        // }

        // if ((degisim == 0) && (ekran_durum != 5)) // ayar gösteriyorsa girmez veya vakitmatik modundaysa(iptal muhtemelen)
        if (degisim == 0)
        {

            if (aravakit_bak == 1)
            {

                if (!ara_vakit_sayfa_bool)
                {
                    ekran_durum = ekran_durum_reg;
                    sayfa++;
                }
                else
                {

                    ekran_durum = 5;
                }
            }
            else
            {

                sayfa++;
            }

            if (sayfa > son_sayfa)
                sayfa = 1;
        }

        if (ayar_geldi) // ekran süre animasyon hız ayar geldi
            ayar_geldi_func();

        degisim = 0;

        animation = !animation;

        ara_vakit_sayfa_bool = !ara_vakit_sayfa_bool;
    }
}
