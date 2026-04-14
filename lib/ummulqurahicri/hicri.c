#include "hicri_tablo.h"

int gun_d = 0;
int ay_d = 0;
int yil_d = 0;

int hicri_hesap(int _gun, int _ay, int _yil)
{

    // bcd2dec
    gun_d = ((_gun >> 4) * 10) + (_gun & 0x0F);
    ay_d = ((_ay >> 4) * 10) + (_ay & 0x0F);
    yil_d = ((_yil >> 4) * 10) + (_yil & 0x0F);

    if(yil_d > 43)
        return 0;

    // 31agustos2038 saban1
    if ((gun_d == 31) && (ay_d == 8) && (yil_d == 38))
        return 600801;

    if (gun_d < hicri_t[yil_d - 23][ay_d - 1][0])
        return ((hicri_t[yil_d - 23][ay_d - 1][1] * 10000) + (hicri_t[yil_d - 23][ay_d - 1][2] * 100) + (gun_d + hicri_t[yil_d - 23][ay_d - 1][3]));

    return ((hicri_t[yil_d - 23][ay_d - 1][4] * 10000) + (hicri_t[yil_d - 23][ay_d - 1][5] * 100) + (gun_d + hicri_t[yil_d - 23][ay_d - 1][6]));
}