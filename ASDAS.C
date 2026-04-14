void vakitmatik_mode(int v_ct , bool imsak_gunes){


// 0 imsak 1 gunes
ortak_data[0]=' ';
ortak_data[1]=' ';
ortak_data[2]=' ';

if(imsak_gunes){
ortak_data[3]=221;
ortak_data[4]='M';
ortak_data[5]='S';
ortak_data[6]='A';
ortak_data[7]='K';
ortak_data[8]=' ';
ortak_data[9]=' ';
ortak_data[10]=vakit_data[v_ct];
ortak_data[11]=vakit_data[v_ct+1];
ortak_data[12]=':';
ortak_data[13]=vakit_data[v_ct+2];
ortak_data[14]=vakit_data[v_ct+3];
}else{
ortak_data[3]='G';
ortak_data[4]=220;
ortak_data[5]='N';
ortak_data[6]='E';
ortak_data[7]=222;
ortak_data[8]=' ';
ortak_data[9]=' ';
ortak_data[10]=vakit_data[v_ct+4];
ortak_data[11]=vakit_data[v_ct+5];
ortak_data[12]=':';
ortak_data[13]=vakit_data[v_ct+7];
ortak_data[14]=vakit_data[v_ct+8];
}
ortak_data[15] = '\n';

ortak_data[16]=214;
ortak_data[17]=208;
ortak_data[18]='L';
ortak_data[19]='E';
ortak_data[20]=' ';
ortak_data[21]=' ';
ortak_data[22]=' ';
ortak_data[23]=vakit_data[v_ct+9];
ortak_data[24]=vakit_data[v_ct+10];
ortak_data[25]=':';
ortak_data[26]=vakit_data[v_ct+11];
ortak_data[27]=vakit_data[v_ct+12];

ortak_data[28] = '\n';

ortak_data[29]=221;
ortak_data[30]='K';
ortak_data[31]=221;
ortak_data[32]='N';
ortak_data[33]='D';
ortak_data[34]=221;
ortak_data[35]=' ';
ortak_data[36]=vakit_data[v_ct+9];
ortak_data[37]=vakit_data[v_ct+10];
ortak_data[38]=':';
ortak_data[39]=vakit_data[v_ct+11];
ortak_data[40]=vakit_data[v_ct+12];

ortak_data[41] = '\n';

ortak_data[42]='A';
ortak_data[43]='K';
ortak_data[44]=222;
ortak_data[45]='A';
ortak_data[46]='M';
ortak_data[47]=' ';
ortak_data[48]=' ';
ortak_data[49]=vakit_data[v_ct+9];
ortak_data[50]=vakit_data[v_ct+10];
ortak_data[51]=':';
ortak_data[52]=vakit_data[v_ct+11];
ortak_data[53]=vakit_data[v_ct+12];

ortak_data[54] = '\n';

ortak_data[55]='Y';
ortak_data[56]='A';
ortak_data[57]='T';
ortak_data[58]='S';
ortak_data[59]='I';
ortak_data[60]=' ';
ortak_data[61]=' ';
ortak_data[62]=vakit_data[v_ct+9];
ortak_data[63]=vakit_data[v_ct+10];
ortak_data[64]=':';
ortak_data[65]=vakit_data[v_ct+11];
ortak_data[66]=vakit_data[v_ct+12];

ortak_data[67] = '\n';

}