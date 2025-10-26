#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Yolcu bilgisi için düðüm yapýsý
struct YolcuDugumu {
    char isim[40];
    char gidilecekSehir[40];
    struct YolcuDugumu* sonraki;
};

// Baðlý liste yapýsý
struct UcusListesi {
    struct YolcuDugumu* bas;
};

// Yeni bir yolcu düðümü oluþturma
struct YolcuDugumu* YeniYolcuDugumu(char isim[],char gidilecekSehir[]) {


	
    struct YolcuDugumu* yeniDugum = (struct YolcuDugumu*)malloc(sizeof(struct YolcuDugumu));
    strcpy(yeniDugum->isim, isim);
    strcpy(yeniDugum->gidilecekSehir, gidilecekSehir);
    yeniDugum->sonraki = NULL;
    return yeniDugum;
	   
}

// Yeni bir uçuþ bilgisi eklemek
void UcusBilgisiEkle(struct UcusListesi* ucusListesi) {
    char isim[40];
    char gidilecekSehir[40];

    printf("Yolcunun adini giriniz: ");
    scanf("%s", isim);
    printf("Gidecegi sehri giriniz: ");
    scanf("%s", gidilecekSehir);

    struct YolcuDugumu* yeniDugum = YeniYolcuDugumu(isim, gidilecekSehir);

    if (ucusListesi->bas == NULL) {
        // Liste boþsa
        ucusListesi->bas = yeniDugum;
    } else {
        // Liste doluysa
        yeniDugum->sonraki = ucusListesi->bas;
        ucusListesi->bas = yeniDugum;
    }

    printf("Yeni ucus eklendi.Yolcu ismi:%s,Rota:Istanbul->%s",isim,gidilecekSehir);
}

// Uçuþ seferlerindeki yolcularýn isimlerini listeleme
void YolculariListele(struct UcusListesi* ucusListesi) {
    struct YolcuDugumu* current = ucusListesi->bas;

    if (current == NULL) {
        printf("Listede hic yolcu yok.\n");
        return;
    }

    printf("Ucus Seferlerindeki Yolcular:\n");
    while (current != NULL) {
        printf("Yolcu: %s, Sehir: %s\n", current->isim, current->gidilecekSehir);
        current = current->sonraki;
    }
}

// Uçuþ seferlerindeki þehirlerin isimlerini listeleme
void SehirleriListele(struct UcusListesi* ucusListesi) {
    struct YolcuDugumu* current = ucusListesi->bas;

    if (current == NULL) {
        printf("Ucus seferi yok.\n");
        return;
    }

    printf("Uçuþ Seferlerindeki sehirler:\n");
    while (current != NULL) {
        printf("%s\n", current->gidilecekSehir);
        current = current->sonraki;
    }
}

// Uçuþ seferlerindeki yolcularýn ve þehirlerin isimlerini birlikte listeleme
void YolcularVeSehirleriListele(struct UcusListesi* ucusListesi) {
    struct YolcuDugumu* current = ucusListesi->bas;

    if (current == NULL) {
        printf("Listede hic yolcu yok.\n");
        return;
    }

    printf("Ucus Seferlerindeki Yolcular ve Sehirler:\n");
    while (current != NULL) {
        printf("Yolcu: %s, Sehir: %s\n", current->isim, current->gidilecekSehir);
        current = current->sonraki;
    }
}

// Kaç adet uçuþ seferi olduðunu listeleme
void UcusSayisiniListele(struct UcusListesi* ucusListesi) {
    struct YolcuDugumu* current = ucusListesi->bas;
    int i = 0;
if(current=NULL){
printf("Hic ucus seferi bulunmamaktadir");
	
}
    while (current != NULL) {
        i++;
        current = current->sonraki;
    }

    printf("Toplam %d adet ucus seferi bulunmaktadýr.\n", i);
}

// Belirli bir uçuþ seferini silme
void UcusSil(struct UcusListesi* ucusListesi) {
    char isim[40];
    printf("Silmek istediðiniz yolcunun adini girin: ");
    scanf("%s", isim);

    struct YolcuDugumu* current = ucusListesi->bas;
    struct YolcuDugumu* onceki = NULL;

    while (current != NULL && strcmp(current->isim, isim) != 0) {
        onceki = current;
        current = current->sonraki;
    }

    if (current == NULL) {
        printf("Belirtilen isimde bir yolcu bulunamadi.\n");
        return;
    }

    if (onceki == NULL) {
        // Silinen düðüm baþtaysa
        ucusListesi->bas = current->sonraki;
    } else {
        // Silinen düðüm ortadaysa veya sondaysa
        onceki->sonraki = current->sonraki;
    }

    free(current);
    printf("Ucus bilgisi basariyla silindi.\n");
}

// Menüyü gösterme

	
	int main() {
    struct UcusListesi* ucusListesi = (struct UcusListesi*)malloc(sizeof(struct UcusListesi));
    ucusListesi->bas = NULL;

    int secim;

    do {
    	  printf("\nMenu:\n");
    printf("1. Yeni ucus bilgisi ekle\n");
    printf("2. Ucus seferlerindeki yolculari listele\n");
    printf("3. Ucus seferlerindeki sehirleri listele\n");
    printf("4. Ucus seferlerindeki yolculari ve sehirleri birlikte listele\n");
    printf("5. Kac adet ucus seferi olduðunu listele\n");
    printf("6. Ucus seferi sil\n");
    printf("7. Cikis\n");
    		
    	
        
        printf("Seciminizi yapiniz (1-7): ");
        scanf("%d", &secim);

        switch (secim) {
            case 1:
                UcusBilgisiEkle(ucusListesi);
                break;
            case 2:
                YolculariListele(ucusListesi);
                break;
            case 3:
                SehirleriListele(ucusListesi);
                break;
            case 4:
                YolcularVeSehirleriListele(ucusListesi);
                break;
            case 5:
                UcusSayisiniListele(ucusListesi);
                break;
            case 6:
                UcusSil(ucusListesi);
                break;
            case 7:
                printf("Programdan çýkýlýyor...\n");
                break;
            default:
                printf("Geçersiz seçim! Lütfen tekrar deneyin.\n");
        }

    } while (secim != 7);

	
	
	return 0;
}
