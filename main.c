#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <math.h>

void EnBuyukEnKucuk(const double *sonuclar,int n,int *buyukIndis,int *kucukIndis){
    *buyukIndis = 0;
    *kucukIndis = 0;

    for(int i = 1; i < n; i++){
        if(*(sonuclar+i) > *(sonuclar+*buyukIndis)){
            *buyukIndis = i;
        }

        if(*(sonuclar+i) < *(sonuclar+*kucukIndis)){
            *kucukIndis = i;
        }
    }
}

void isiMiktari(const char **malzemeler,const double *c,const char *muhendis,int Sicil_No){

    double *sonuclar = malloc(8*sizeof(double));
    if(sonuclar == 0){
        printf("Bellek Ayrılamadı,Programı yeniden başlatın lütfen");
        return;
    }
    double kutle,sicakD;
    printf("Numunenin kütle miktarını giriniz: ");
    scanf("%lf",&kutle);
    printf("\nNumunenin sıcaklık değişimini giriniz: ");
    scanf("%lf",&sicakD);
    kutle = (kutle < 0.0)? -kutle: kutle;

    for(int j=0 ; j<8 ; j++){
        *(sonuclar+j) = kutle*(*(c + j))*sicakD;
        printf("\n\n%s malzemesinin verdiği ısı miktarı %.2lf J\n",*(malzemeler + j),*(sonuclar+j));
        if (*(sonuclar+j) < 0){
            printf("Malzeme ısı vermiştir");}
        else if(*(sonuclar+j) > 0){
            printf("Malzeme ısı almıştır");}
        else{
            printf("Isı alışverişi olmamıştır");}
    }

    int buyukIndis,kucukIndis;
    EnBuyukEnKucuk(sonuclar,8,&buyukIndis,&kucukIndis);

    printf("\n\n============================================\n");
    printf("              DENEY TUTANAGI                \n");
    printf("============================================\n");

    printf("Muhendis     : %s\n", muhendis);
    printf("Sicil No     : %d\n", Sicil_No);
    printf("Deney No     : 1\n");
    printf("Deney Adi    : Isi Miktari Deneyi\n");

    printf("--------------------------------------------\n");

    printf("Kutle        : %.2f kg\n", kutle);
    printf("Sicaklik Farki : %.2f C\n", sicakD);
    printf("Formul       : Q = m * c * DeltaT\n");

    printf("--------------------------------------------\n");
    printf("%-15s %15s\n", "MALZEME", "ISI (J)");
    printf("--------------------------------------------\n");

    for(int j = 0; j < 8; j++){
    printf("%-15s %15.2f\n",*(malzemeler+j), *(sonuclar+j));
    }

    printf("--------------------------------------------\n");
    printf("En Yuksek : %s (%.2f J)\n",*(malzemeler+buyukIndis),*(sonuclar+buyukIndis));
    printf("En Dusuk  : %s (%.2f J)\n",*(malzemeler+kucukIndis),*(sonuclar+kucukIndis));
    printf("--------------------------------------------\n");

    if(sicakD < 0){
    printf("SONUC: Malzemeler isi vermistir.\n");
    }
    else if(sicakD > 0){
    printf("SONUC: Malzemeler isi almistir.\n");
    }
    else{
    printf("SONUC: Isi alisverisi olmamistir.\n");
    }

    printf("============================================\n");
    printf("             DENEY TAMAMLANDI               \n");
    printf("============================================\n");

    free(sonuclar);

     }

void sicaklikDegisimi(const char **malzemeler,const double *c,const char *muhendis,int Sicil_No){

    double *sonuclar = malloc(8*sizeof(double));
    if(sonuclar == 0){
        printf("Bellek Ayrılamadı,Programı yeniden başlatın lütfen");
        return;}
    double kutle,verilenIsi;
    do{ printf("Numunenin kütle miktarını giriniz: ");
        scanf("%lf",&kutle);
       if(kutle <= 0)
        printf("Kutle sıfır veya sıfırdan küçük olamaz");
       }while(kutle <= 0);

    printf("\nVerilen ısı miktarını giriniz: ");
    scanf("%lf",&verilenIsi);

    for(int j=0 ; j<8 ; j++){
        *(sonuclar+j) = verilenIsi/(kutle*(*(c+j)));
        printf("\n\n%s malzemesinin sıcaklığının değişeceği miktar %.2lf C\n",*(malzemeler + j),*(sonuclar+j));
        }
    int buyukIndis,kucukIndis;
    EnBuyukEnKucuk(sonuclar,8,&buyukIndis,&kucukIndis);

    printf("\n\n============================================\n");
    printf("              DENEY TUTANAGI                \n");
    printf("============================================\n");

    printf("Muhendis       : %s\n", muhendis);
    printf("Sicil No       : %d\n", Sicil_No);
    printf("Deney No       : 2\n");
    printf("Deney Adi      : Sicaklik Degisimi Deneyi\n");

    printf("--------------------------------------------\n");

    printf("Kutle          : %.2f kg\n", kutle);
    printf("Verilen Isi    : %.2f J\n", verilenIsi);
    printf("Formul         : DeltaT = Q / (m * c)\n");

    printf("--------------------------------------------\n");
    printf("%-15s %-15s\n", "MALZEME", "SICAKLIK (C)");
    printf("--------------------------------------------\n");

    for(int j = 0; j < 8; j++){
        printf("%-15s %-15.2f\n",*(malzemeler+j), *(sonuclar+j));
               }

    printf("--------------------------------------------\n");
    printf("En Yuksek : %s (%.2f C)\n",*(malzemeler+buyukIndis),*(sonuclar+buyukIndis));
    printf("En Dusuk  : %s (%.2f C)\n",*(malzemeler+kucukIndis),*(sonuclar+kucukIndis));
    printf("--------------------------------------------\n");

    if(verilenIsi > 0){
        printf("SONUC: Malzemelerin sicakligi artmistir.\n");}
    else if(verilenIsi < 0){
        printf("SONUC: Malzemelerin sicakligi azalmistir.\n");}
    else{
        printf("SONUC: Sicaklik degisimi olmamistir.\n");}

    printf("============================================\n");
    printf("             DENEY TAMAMLANDI               \n");
    printf("============================================\n");

    free(sonuclar);
    }

void kutleOlcumDeneyi(const char **malzemeler,const double *rho,const char *muhendis,int Sicil_No){
     double *sonuclar = malloc(8*sizeof(double));
    if(sonuclar == 0){
        printf("Bellek Ayrılamadı,Programı yeniden başlatın lütfen");
        return;}

    double hacim;
    printf("Numunenin hacmini giriniz: ");
    scanf("%lf",&hacim);

    for(int j=0 ; j<8 ; j++){
        *(sonuclar+j) = (*(rho+j))*hacim;
        printf("\n\n%s malzemesinin verilen hacim için kütlesi %.2lf kg\n",*(malzemeler + j),*(sonuclar+j));
        }
    int buyukIndis,kucukIndis;
    EnBuyukEnKucuk(sonuclar,8,&buyukIndis,&kucukIndis);

    printf("\n\n============================================\n");
    printf("              DENEY TUTANAGI                \n");
    printf("============================================\n");

    printf("Muhendis       : %s\n", muhendis);
    printf("Sicil No       : %d\n", Sicil_No);
    printf("Deney No       : 3\n");
    printf("Deney Adi      : Kutle Olcum Deneyi\n");

    printf("--------------------------------------------\n");

    printf("Hacim          : %.2f m^3\n", hacim);
    printf("Formul         : m = rho * V\n");

    printf("--------------------------------------------\n");
    printf("%-15s %-15s\n", "MALZEME", "KUTLE (kg)");
    printf("--------------------------------------------\n");

    for (int j = 0; j < 8; j++) {
        printf("%-15s %-15.2f\n", *(malzemeler + j), *(sonuclar + j));
    }

    printf("--------------------------------------------\n");
    printf("En Yuksek : %s (%.2f kg)\n", *(malzemeler + buyukIndis), *(sonuclar + buyukIndis));
    printf("En Dusuk  : %s (%.2f kg)\n", *(malzemeler + kucukIndis), *(sonuclar + kucukIndis));
    printf("--------------------------------------------\n");


    printf("============================================\n");
    printf("             DENEY TAMAMLANDI               \n");
    printf("============================================\n");

    free(sonuclar);
    }

void isiSiğasiDeneyi(const char **malzemeler,const double *c,const double *rho,const char *muhendis,int Sicil_No){
     double *sonuclar = malloc(8*sizeof(double));
    if(sonuclar == 0){
        printf("Bellek Ayrılamadı,Programı yeniden başlatın lütfen");
        return;}

    double hacim;
    printf("Numunenin hacmini giriniz: ");
    scanf("%lf",&hacim);
    hacim = (hacim < 0.0)? -hacim: hacim;

    for(int j=0 ; j<8 ; j++){
        *(sonuclar+j) = (*(rho+j))*hacim*(*(c+j));
        printf("\n\n%s malzemesinin verilen hacim için ısı sığası %.2lf J/K\n",*(malzemeler + j),*(sonuclar+j));
        }
    int buyukIndis,kucukIndis;
    EnBuyukEnKucuk(sonuclar,8,&buyukIndis,&kucukIndis);

    printf("\n\n============================================\n");
    printf("              DENEY TUTANAGI                \n");
    printf("============================================\n");

    printf("Muhendis       : %s\n", muhendis);
    printf("Sicil No       : %d\n", Sicil_No);
    printf("Deney No       : 4\n");
    printf("Deney Adi      : Isi Sigasi Deneyi\n");

    printf("--------------------------------------------\n");

    printf("Hacim          : %.2f m^3\n", hacim);
    printf("Formul         : C = rho * V * c\n");

    printf("--------------------------------------------\n");
    printf("%-15s %-15s\n", "MALZEME", "ISI SIGASI (J/K)");
    printf("--------------------------------------------\n");

    for (int j = 0; j < 8; j++) {
        printf("%-15s %-15.2f\n", *(malzemeler + j), *(sonuclar + j));
    }

    printf("--------------------------------------------\n");
    printf("En Yuksek : %s (%.2f J/K)\n", *(malzemeler + buyukIndis), *(sonuclar + buyukIndis));
    printf("En Dusuk  : %s (%.2f J/K)\n", *(malzemeler + kucukIndis), *(sonuclar + kucukIndis));
    printf("--------------------------------------------\n");


    printf("============================================\n");
    printf("             DENEY TAMAMLANDI               \n");
    printf("============================================\n");

    free(sonuclar);
    }

void boycaUzamaDeneyi(const char **malzemeler,const double *alfa,const char *muhendis,int Sicil_No){
    double *sonuclar = malloc(8*sizeof(double));
    if(sonuclar == 0){
        printf("Bellek Ayrılamadı,Programı yeniden başlatın lütfen");
        return;}
    double *sonuclar2 = malloc(8*sizeof(double));
    if(sonuclar2 == 0){
        printf("Bellek Ayrılamadı,Programı yeniden başlatın lütfen");
        return;}

    double cubukİlkBoy,sıcakD;
    printf("Çubuğun ilk boyunu giriniz: ");
    scanf("%lf",&cubukİlkBoy);
    printf("Çubuğun sıcaklık değişimini giriniz: ");
    scanf("%lf",&sıcakD);
    cubukİlkBoy = (cubukİlkBoy < 0.0)? -cubukİlkBoy: cubukİlkBoy;

    for(int j=0 ; j<8 ; j++){
        *(sonuclar+j) = cubukİlkBoy*(*(alfa+j))*sıcakD;
        *(sonuclar2+j) = cubukİlkBoy + (*(sonuclar+j));
        printf("\n\n%s malzemesinin verilen veriler için boy değişimi %.2lf mm\n",*(malzemeler + j),*(sonuclar+j));
        printf("\n\n%s malzemesinin verilen veriler için son boyu %.6lf m\n",*(malzemeler + j),*(sonuclar2+j));
        }
    int buyukIndis,kucukIndis;
    EnBuyukEnKucuk(sonuclar,8,&buyukIndis,&kucukIndis);

    printf("\n\n============================================\n");
    printf("              DENEY TUTANAGI                \n");
    printf("============================================\n");

    printf("Muhendis       : %s\n", muhendis);
    printf("Sicil No       : %d\n", Sicil_No);
    printf("Deney No       : 5\n");
    printf("Deney Adi      : Boyca Uzama Deneyi\n");

    printf("--------------------------------------------\n");

    printf("Ilk Boy (L0)   : %.2f m\n", cubukİlkBoy);
    printf("Sicaklik Fark. : %.2f C\n", sıcakD);
    printf("Formul         : deltaL = L0 * alpha * deltaT, L = L0 + deltaL\n");

    printf("--------------------------------------------\n");
    printf("%-12s %-14s %-15s\n", "MALZEME", "delta L (mm)", "SON BOY L (m)");
    printf("--------------------------------------------\n");

    for (int j = 0; j < 8; j++) {
        double sonBoy_m = cubukİlkBoy + (*(sonuclar + j)) / 1000.0;
        printf("%-12s %-14.2f %-15.6f\n", *(malzemeler + j), *(sonuclar + j), sonBoy_m);
    }

    printf("--------------------------------------------\n");
    printf("En Yuksek : %s (%.2f mm)\n", *(malzemeler + buyukIndis), *(sonuclar + buyukIndis));
    printf("En Dusuk  : %s (%.2f mm)\n", *(malzemeler + kucukIndis), *(sonuclar + kucukIndis));
    printf("--------------------------------------------\n");

    if (sıcakD > 0) {
        printf("SONUC: Sicaklik artisi nedeniyle cubuklar uzamistir.\n");
    } else if (sıcakD < 0) {
        printf("SONUC: Sicaklik azalisi nedeniyle cubuklar kisalmistir.\n");
    } else {
        printf("SONUC: Sicaklik degisimi olmadigi icin boy degisimi yoktur.\n");
    }

    printf("============================================\n");
    printf("             DENEY TAMAMLANDI               \n");
    printf("============================================\n");

    free(sonuclar);
    }

void hacimceGenleşmeDeneyi(const char **malzemeler,const double *alfa,const char *muhendis,int Sicil_No){
    double *sonuclar = malloc(8*sizeof(double));
    if(sonuclar == 0){
        printf("Bellek Ayrılamadı,Programı yeniden başlatın lütfen");
        return;}

    double hacim,sicakD;
    printf("Numunenin başlangıç hacmini giriniz: ");
    scanf("%lf",&hacim);
    hacim = (hacim < 0.0)? -hacim: hacim;
    printf("Numunenin sıcaklık değişimini giriniz: ");
    scanf("%lf",&sicakD);

    for(int j=0 ; j<8 ; j++){
        *(sonuclar+j) = hacim*(3*(*(alfa+j)))*sicakD;
        printf("\n\n%s malzemesinin verilen veriler için hacimdeki değişimi %.2lf cm^3\n",*(malzemeler + j),*(sonuclar+j));
        }
    int buyukIndis,kucukIndis;
    EnBuyukEnKucuk(sonuclar,8,&buyukIndis,&kucukIndis);

    printf("\n\n============================================\n");
    printf("              DENEY TUTANAGI                \n");
    printf("============================================\n");

    printf("Muhendis       : %s\n", muhendis);
    printf("Sicil No       : %d\n", Sicil_No);
    printf("Deney No       : 6\n");
    printf("Deney Adi      : Hacimce Genlesme Deneyi\n");

    printf("--------------------------------------------\n");

    printf("Ilk Hacim (V0) : %.2f m^3\n", hacim);
    printf("Sicaklik Fark. : %.2f C\n", sicakD);
    printf("Formul         : deltaV = V0 * (3 * alpha) * deltaT\n");

    printf("--------------------------------------------\n");
    printf("%-15s %-15s\n", "MALZEME", "deltaV (cm^3)");
    printf("--------------------------------------------\n");

    for (int j = 0; j < 8; j++) {
        printf("%-15s %-15.2f\n", *(malzemeler + j), *(sonuclar + j));
    }

    printf("--------------------------------------------\n");
    printf("En Yuksek : %s (%.2f cm^3)\n", *(malzemeler + buyukIndis), *(sonuclar + buyukIndis));
    printf("En Dusuk  : %s (%.2f cm^3)\n", *(malzemeler + kucukIndis), *(sonuclar + kucukIndis));
    printf("--------------------------------------------\n");

    if (sicakD > 0) {
        printf("SONUC: Sicaklik artisi nedeniyle cisimlerin hacmi artmistir.\n");
    } else if (sicakD < 0) {
        printf("SONUC: Sicaklik azalisi nedeniyle cisimlerin hacmi azalmistir.\n");
    } else {
        printf("SONUC: Sicaklik degisimi olmadigi icin hacim degisimi yoktur.\n");
    }

    printf("============================================\n");
    printf("             DENEY TAMAMLANDI               \n");
    printf("============================================\n");

    free(sonuclar);
    }

void isiIletimiDeneyi(const char **malzemeler,const double *k,const char *muhendis,int Sicil_No){
    double *sonuclar = malloc(8*sizeof(double));
    if(sonuclar == 0){
        printf("Bellek Ayrılamadı,Programı yeniden başlatın lütfen");
        return;}

    double levhaAlan,kalinlik,sicakTS,sogukTS;
    printf("Levhanın alanını giriniz: ");
    scanf("%lf",&levhaAlan);
    levhaAlan = (levhaAlan < 0.0)? -levhaAlan:levhaAlan;
    do{printf("Levhanın kalınlığını giriniz: ");
    scanf("%lf",&kalinlik);

    if(kalinlik == 0)
        printf("Levha kalınlığı sıfır olamaz");
    }while(kalinlik == 0);

    printf("Levhanın sıcak tarafı için sıcaklık: ");
    scanf("%lf",&sicakTS);
    printf("Levhanın soğuk tarafı için sıcaklık: ");
    scanf("%lf",&sogukTS);

    for(int j=0 ; j<8 ; j++){
        *(sonuclar+j) = ((*(k+j))*levhaAlan*(sicakTS-sogukTS))/kalinlik;
        printf("\n\n%s malzemesinin levhasından verilen veriler için birim zamanda geçen ısı %.2lf W\n",*(malzemeler + j),*(sonuclar+j));
        }
    int buyukIndis,kucukIndis;
    EnBuyukEnKucuk(sonuclar,8,&buyukIndis,&kucukIndis);

    printf("\n\n============================================\n");
    printf("              DENEY TUTANAGI                \n");
    printf("============================================\n");

    printf("Muhendis       : %s\n", muhendis);
    printf("Sicil No       : %d\n", Sicil_No);
    printf("Deney No       : 7\n");
    printf("Deney Adi      : Isi Iletimi Deneyi\n");

    printf("--------------------------------------------\n");

    printf("Alan (A)       : %.2f m^2\n", levhaAlan);
    printf("Kalinlik (d)   : %.2f m\n", kalinlik);
    printf("Sicak Taraf T1 : %.2f C\n", sicakTS);
    printf("Soguk Taraf T2 : %.2f C\n", sogukTS);
    printf("Formul         : P = (k * A * (T1 - T2)) / d\n");

    printf("--------------------------------------------\n");
    printf("%-15s %-15s\n", "MALZEME", "ISI AKISI (W)");
    printf("--------------------------------------------\n");

    for (int j = 0; j < 8; j++) {
        printf("%-15s %-15.2f\n", *(malzemeler + j), *(sonuclar + j));
    }

    printf("--------------------------------------------\n");
    printf("En Yuksek : %s (%.2f W)\n", *(malzemeler + buyukIndis), *(sonuclar + buyukIndis));
    printf("En Dusuk  : %s (%.2f W)\n", *(malzemeler + kucukIndis), *(sonuclar + kucukIndis));
    printf("--------------------------------------------\n");

    if (sicakTS > sogukTS) {
        printf("SONUC: Sicak taraftan soguk tarafa dogru isi iletimi gerceklesmistir.\n");
    } else if (sicakTS < sogukTS) {
        printf("SONUC: T2 > T1 oldugu icin isi akisi ters yonde (T2'den T1'e) olusmustur.\n");
    } else {
        printf("SONUC: Iki yuzey arasinda sicaklik farki olmadigi icin net isi iletimi yoktur.\n");
    }

    printf("============================================\n");
    printf("             DENEY TAMAMLANDI               \n");
    printf("============================================\n");

    free(sonuclar);
    }

void isiticiSuresiDeneyi(const char **malzemeler,const double *c,const char *muhendis,int Sicil_No){
    double *sonuclar = malloc(8*sizeof(double));
    if(sonuclar == 0){
        printf("Bellek Ayrılamadı,Programı yeniden başlatın lütfen");
        return;}

    double kutle,sicaklikArtis,isiticiGuc;
    printf("Numunenin kütlesini giriniz: ");
    scanf("%lf",&kutle);
    do{printf("Numunenin sıcaklığının ne kadar artıcağını giriniz: ");
        scanf("%lf",&sicaklikArtis);
    kutle = (kutle < 0.0)? -kutle: kutle;

        if(sicaklikArtis < 0)
            printf("Sıcaklık artışı negatif olamaz yeniden giriniz");
        }while(sicaklikArtis < 0);
    printf("Isıtıcının gücünü giriniz: ");
    scanf("%lf",&isiticiGuc);
    isiticiGuc = (isiticiGuc < 0.0)? -isiticiGuc:isiticiGuc;

    for(int j=0 ; j<8 ; j++){
        *(sonuclar+j) = (kutle*(*(c+j))*sicaklikArtis)/isiticiGuc;
        int toplamSure = *(sonuclar+j);
        int dakika = toplamSure/60;
        int saniye = toplamSure%60;
        printf("\n\n%s malzemesinin numunesinin sıcaklığını arttırmak için gerekli süre %d dk:%d sn\n",*(malzemeler + j),dakika,saniye);
        }
    int buyukIndis,kucukIndis;
    EnBuyukEnKucuk(sonuclar,8,&buyukIndis,&kucukIndis);

    printf("\n\n============================================\n");
    printf("              DENEY TUTANAGI                \n");
    printf("============================================\n");

    printf("Muhendis       : %s\n", muhendis);
    printf("Sicil No       : %d\n", Sicil_No);
    printf("Deney No       : 8\n");
    printf("Deney Adi      : Isitici Suresi Deneyi\n");

    printf("--------------------------------------------\n");

    printf("Kutle (m)      : %.2f kg\n", kutle);
    printf("Sicaklik Art.  : %.2f C\n", sicaklikArtis);
    printf("Guc (P)        : %.2f W\n", isiticiGuc);
    printf("Formul         : t = (m * c * deltaT) / P\n");

    printf("--------------------------------------------\n");
    printf("%-12s %-14s %-15s\n", "MALZEME", "SURE (s)", "SURE (dk:sn)");
    printf("--------------------------------------------\n");

    for (int j = 0; j < 8; j++) {
        int toplamSure = *(sonuclar + j);
        int dakika = toplamSure / 60;
        int saniye = toplamSure % 60;
        printf("%-12s %-14.2d %02d:%02d\n", *(malzemeler + j),toplamSure,dakika,saniye);
    }

    printf("--------------------------------------------\n");
    printf("En Yuksek : %s (%.2f s)\n", *(malzemeler + buyukIndis), *(sonuclar + buyukIndis));
    printf("En Dusuk  : %s (%.2f s)\n", *(malzemeler + kucukIndis), *(sonuclar + kucukIndis));
    printf("--------------------------------------------\n");

    if (sicaklikArtis > 0.0) {
        printf("SONUC: Istenen sicaklik artisina en gec %s, en erken %s ulasir.\n",
               *(malzemeler + buyukIndis), *(malzemeler + kucukIndis));
    } else {
        printf("SONUC: Sicaklik artisi 0 C girildigi icin gereken isitma suresi 0.00 s'dir.\n");
    }

    printf("============================================\n");
    printf("             DENEY TAMAMLANDI               \n");
    printf("============================================\n");

    free(sonuclar);
    }

void isilDengeKalorimetreDeneyi(const char **malzemeler,const double *c,const char *muhendis,int Sicil_No){
    double *sonuclar = malloc(8*sizeof(double));
    if(sonuclar == 0){
        printf("Bellek Ayrılamadı,Programı yeniden başlatın lütfen");
        return;}

    double sicaklik,kutle,suSicaklik,suKutle,suOzkutle = 1;
    printf("Numunenin sıcaklığını giriniz: ");
    scanf("%lf",&sicaklik);
    printf("Numunenin kütlesini giriniz: ");
    scanf("%lf",&kutle);
    printf("Suyun sıcaklığını giriniz: ");
    scanf("%lf",&suSicaklik);
    printf("Suyun Kütlesini giriniz: ");
    scanf("%lf",&suKutle);
    kutle = (kutle < 0.0)? -kutle: kutle;
    suKutle = (suKutle < 0.0)? -suKutle: suKutle;

    for (int j = 0; j < 8; j++){
        *(sonuclar+j) = (kutle*(*(c+j))*sicaklik)+(suKutle*suOzkutle*suSicaklik)/(kutle*(*(c+j)))+(suKutle*suOzkutle);
        printf("\n\n%s malzemesinin verilen veriler için su ile denge sıcaklığı %.2lf C\n",*(malzemeler + j),*(sonuclar+j));
        }
        int buyukIndis,kucukIndis;
    EnBuyukEnKucuk(sonuclar,8,&buyukIndis,&kucukIndis);

    printf("\n\n============================================\n");
    printf("              DENEY TUTANAGI                \n");
    printf("============================================\n");

    printf("Muhendis       : %s\n", muhendis);
    printf("Sicil No       : %d\n", Sicil_No);
    printf("Deney No       : 9\n");
    printf("Deney Adi      : Isil Denge (Kalorimetre) Deneyi\n");

    printf("--------------------------------------------\n");

    printf("m1 (Malzeme)   : %.2f kg\n", kutle);
    printf("T1 (Malzeme)   : %.2f C\n", sicaklik);
    printf("m2 (Su)        : %.2f kg\n", suKutle);
    printf("T2 (Su)        : %.2f C\n", suSicaklik);
    printf("c_su Sabiti    : %.0f J/(kg*K)\n", suOzkutle);
    printf("Formul         : T_son = (m1*c*T1 + m2*c_su*T2) / (m1*c + m2*c_su)\n");

    printf("--------------------------------------------\n");
    printf("%-15s %-15s\n", "MALZEME", "T_SON (C)");
    printf("--------------------------------------------\n");

    for (int j = 0; j < 8; j++) {
        printf("%-15s %-15.2f\n", *(malzemeler + j), *(sonuclar + j));
    }

    printf("--------------------------------------------\n");
    printf("En Yuksek : %s (%.2f C)\n", *(malzemeler + buyukIndis), *(sonuclar + buyukIndis));
    printf("En Dusuk  : %s (%.2f C)\n", *(malzemeler + kucukIndis), *(sonuclar + kucukIndis));
    printf("--------------------------------------------\n");

    if (sicaklik > suSicaklik) {
        printf("SONUC: malzeme isi verdi, su isi aldi.\n");
    } else if (sicaklik > suSicaklik) {
        printf("SONUC: su isi verdi, malzeme isi aldi.\n");
    } else {
        printf("SONUC: isi alisverisi olmadi.\n");
    }

    printf("============================================\n");
    printf("             DENEY TAMAMLANDI               \n");
    printf("============================================\n");

    free(sonuclar);
    }

int main()
{
    SetConsoleOutputCP(65001);

    const char *malzemeler[8]={"Alüminyum","Bakır","Demir","Gümüş","Altın","Kurşun","Titanyum","Cam"};
    const double c[8]={900,385,450,235,129,128,523,840};
    const double rho[8]={2700,8960,7870,10490,19300,11340,4510,2500};
    const double alfa[8]={23*pow(10,-6),17*pow(10,-6),12*pow(10,-6),19*pow(10,-6),14*pow(10,-6),29*pow(10,-6),86*pow(10,-7),9*pow(10,-6)};
    const double k[8]={237,401,80,429,318,35,22,1};
    int deney_No,cikis;

    int Sicil_No;
    char muhendis[30];
    printf("Lütfen isminizi giriniz: ");
    gets(muhendis);
    printf("\nLaboratuvar sicil numaranızı giriniz: ");
    scanf("%d",&Sicil_No);

    do{
    printf("1.Isı Miktari Deneyi\n2.Sıcaklık Değişimi Deneyi\n3.Kütle Ölçüm Deneyi\n"
           "4.Isı Sığası Deneyi\n5.Boyca Uzama Deneyi\n6.Hacimce Genleşme Deneyi\n7.Isı İletimi Deneyi\n"
           "8.Isıtıcı Süresi Deneyi\n9.Isıl Denge (Kalorimetre) Deneyi"
           "\n\nLütfen bir deney seçiniz(Verilen deney numarasını giriniz): ");
    scanf("%d",&deney_No);

    switch(deney_No){
    case 1:
        isiMiktari(malzemeler,c,muhendis,Sicil_No);
        break;
    case 2:
        sicaklikDegisimi(malzemeler,c,muhendis,Sicil_No);
        break;
    case 3:
        kutleOlcumDeneyi(malzemeler,rho,muhendis,Sicil_No);
        break;
    case 4:
        isiSiğasiDeneyi(malzemeler,c,rho,muhendis,Sicil_No);
        break;
    case 5:
        boycaUzamaDeneyi(malzemeler,alfa,muhendis,Sicil_No);
        break;
    case 6:
        hacimceGenleşmeDeneyi(malzemeler,alfa,muhendis,Sicil_No);
        break;
    case 7:
        isiIletimiDeneyi(malzemeler,k,muhendis,Sicil_No);
        break;
    case 8:
        isiticiSuresiDeneyi(malzemeler,c,muhendis,Sicil_No);
        break;
    case 9:
        isilDengeKalorimetreDeneyi(malzemeler,c,muhendis,Sicil_No);
        break;
    default:
        printf("Gecerli bir numara girmediniz!!!\nLutfen gecerli bir deney numarasi giriniz");
    }
    do{
    printf("\n\nPrograma devam edilsin mi(cıkıs için 0 değerini giriniz devam etmek için ise 1 değerini giriniz): ");
    scanf("%d",&cikis);

    if((cikis != 1) && (cikis != 0))
        printf("Lütfen belirtilen değerlerden birini giriniz");
    }while((cikis != 1) && (cikis != 0));
    }while(cikis != 0);
    printf("\nProgramdan çıkış yaptınız!!");

    return 0;
}
