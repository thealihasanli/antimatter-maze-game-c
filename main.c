// Tüm kodu Yorum satirlari ile yorumladim. Emekleriniz Icin Tesekkurler...

#include <stdio.h> // Standart giris/cikis islevlerini içe aktarir.
#include <stdlib.h> // Standart kütüphane islevlerini içe aktarir.
#include <string.h> // String isleme islevlerini içe aktarir.
#include <time.h> // Zaman islevlerini içe aktarir.
#include <unistd.h> // UNIX standart islevlerini içe aktarir.
#include <conio.h> // Konsol giris/cikis islevlerini ice aktarir.

#define ROWS 7 // Labirentin satir sayisini tanimlar.
#define COLS 15 // Labirentin sütun sayisini tanimlar.
#define ESC 27 // ESC tusunun ASCII degerini tanimlar.
#define MAX_PARTICLES 50 // Toplanabilecek maksimum parçacik sayisini tanimlar.
#define POINTS_PER_HYDROGEN 10 // Hidrojen basina kazanilan puan miktarini tanimlar.
#define GAME_DURATION 60 // Oyunun süresini saniye cinsinden tanimlar.
#define MAX_SCORES 5 // Maksimum skor kayit sayisini tanimlar.

// Kullanici skor bilgilerini tutan yapi (struct).
typedef struct {
    char username[50]; // Kullanici adi.
    int score; // Skor.
} ScoreEntry;

// Kullanici bilgilerini tutan yapi.
typedef struct {
      char username[50]; // Kullanici adi.
      char password[50]; // Sifre.
      char firstName[50]; // Isim.
      char lastName[50]; // Soyisim.
} User;

// Skor tablosunu ekrana yazdiran fonksiyon.
void displayScoreboard() {
    ScoreEntry scores[MAX_SCORES]; // Skorlari saklamak için dizi.
    int numScores = 0; // Saklanan skor sayisi.
    FILE *file = fopen("scores.dat", "rb"); // Skor dosyasini okuma modunda açar.
    if (file == NULL) { // Dosya acilmazsa mesaj yazdirir.
        printf("Skor tablosu bos.\n");
        return;
    }

    ScoreEntry entry; // Geçici skor girisi.
    while (fread(&entry, sizeof(ScoreEntry), 1, file)) { // Dosyadan skor okur.
        int i,j;
        for (i = 0; i < numScores; i++) { // Yeni skoru dogru yere yerlesdirir.
            if (entry.score > scores[i].score) {
                for (j = numScores < MAX_SCORES ? numScores++ : numScores - 1; j > i; j--) {
                    scores[j] = scores[j - 1];
                }
                scores[i] = entry;
                break;
            }
        }
        if (i == numScores && numScores < MAX_SCORES) { // Eger siralama degismediyse, sona ekler.
            scores[numScores++] = entry;
        }
    }
    fclose(file); // Dosyayi kapatir.

    // Skor tablosunu yazdirir.
    printf("\n********* Scoreboard *********\n");
    printf("******** Top 5 Scores ********\n");
    int i;
    for (i = 0; i < numScores; i++) {
        printf("%d. %s : %d\n", i + 1, scores[i].username, scores[i].score);
    }
    printf("******************************\n");
}

// Kullanicinin skorunu kaydeden fonksiyon.
void saveScore(const char *username, int score) {
    ScoreEntry entry;
    strcpy(entry.username, username); // Kullanici adini kopyalar.
    entry.score = score; // Skoru ayarlar.
    
    FILE *file = fopen("scores.dat", "ab"); // Skor dosyasini yazma modunda açar.
    if (file == NULL) { // Dosya acilmazsa hata mesaji verir ve cikar.
        fprintf(stderr, "Dosya açilamadi\n");
        exit(1);
    }
    fwrite(&entry, sizeof(ScoreEntry), 1, file); // Skoru dosyaya yazar.
    fclose(file); // dosyayi kapatir.
}

// Harita yükleyen fonksiyon.
void loadMap(char ***map, const char *filename) {
    *map = (char **)malloc(ROWS * sizeof(char *)); // Satir için bellek ayirir.
    int i,j;
    for (i = 0; i < ROWS; i++) {
        (*map)[i] = (char *)malloc(COLS * sizeof(char)); // Sütun için bellek ayirir.
    }

    FILE *file = fopen(filename, "r"); // Harita dosyasini okuma modunda açar.
    if (file == NULL) { // Dosya acilmazsa hata verir ve cikar.
        perror("Error opening file");
        exit(1);
    }

    // Haritayi dosyadan okur.
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            fscanf(file, "%c", &(*map)[i][j]);
        }
        fscanf(file, "\n"); // Satir sonunu okur.
    }

    fclose(file); // Dosyayi kapatir.
}

// Haritayi ekrana yazdiran fonksiyon.
void printMap(char **map) {
    int i,j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c ", map[i][j]); // Her hücreyi yazdirir.
        }
        printf("\n");
    }
}

// Toplanan parcacikleri ve skoru ekrana yazdiran fonksiyon.
void printCollectedParticles(char collected[], int count, int score) {
    int i;
    printf("\nToplanan atom alti parcaciklar: ");
    for (i = 0; i < count; i++) {
        printf("%c", collected[i]); // Toplanan parcaciklari yazdirir.
        if (i < count - 1) {
            printf(", ");
        }
    }
    printf("\n");
    printf("Score: %d\n", score); // Skoru yazdirir.
}

// Kalan süreyi hesaplayan ve yazdiran fonksiyon.
int printTimeRemaining(time_t startTime) {
    int timePassed = (int)difftime(time(NULL), startTime); // Geçen süreyi hesaplar.
    int timeRemaining = GAME_DURATION - timePassed; // Kalan süreyi hesaplar.
    if (timeRemaining < 0) timeRemaining = 0; // Süre sifirdan küçükse sifirla.
    printf("Oyun Suresi: %d saniye\n", timeRemaining); // Kalan süreyi yazdirir.
    return timeRemaining; // Kalan süreyi döndürür.
}

// Oyuncunun konumunu bulan fonksiyon.
int findPlayer(int *playerX, int *playerY, char **map) {
    int i,j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (map[i][j] == 'X') { // Oyuncunun konumu 'X' ise.
                *playerX = i; // Satir koordinatini ayarla.
                *playerY = j; // Sütun koordinatini ayarla.
                return 1; // Oyuncu bulundu.
            }
        }
    }
    return 0; // Oyuncu bulunamadi.
}

// Parcaciklari yok eden fonksiyon.
void annihilateParticles(char collected[], int *count, int *score) {
    int i, j;
    int particlesAnnihilated = 0; // Parcaciklarin yok edilip edilmedigini takip eder.

    for (i = 0; i < *count && !particlesAnnihilated; i++) {
        for (j = i + 1; j < *count && !particlesAnnihilated; j++) {
            // Eger karsit parcaciklar bulunursa (p ve P, e ve E), yok et.
            if ((collected[i] == 'P' && collected[j] == 'p') ||
                (collected[i] == 'p' && collected[j] == 'P') ||
                (collected[i] == 'E' && collected[j] == 'e') ||
                (collected[i] == 'e' && collected[j] == 'E')) {

                memmove(&collected[i], &collected[i + 1], *count - i - 1); // ilk parçacigi sil.
                memmove(&collected[j - 1], &collected[j], *count - j - 1); // ikinci parçacigi sil.
                *count -= 2; // Toplanan parcacik sayisini azalt.
                particlesAnnihilated = 1; // parcaciklar yok edildi.
            }
        }
    }

    if (particlesAnnihilated) {
        // Eger parcaciklar yok edildiyse, fonksiyonu tekrar cagir.
        annihilateParticles(collected, count, score);
    } else {
        *score = calculateAntiHydrogen(collected, *count) * POINTS_PER_HYDROGEN; // Skoru güncelle.
    }
}

// Karsit hidrojen sayisini hesaplayan fonksiyon.
int calculateAntiHydrogen(char collected[], int count) {
    int pCount = 0, eCount = 0, i;
    for (i = 0; i < count; i++) {
        if (collected[i] == 'p') pCount++; // p- sayisini hesapla.
        if (collected[i] == 'E') eCount++; // e+ sayisini hesapla.
    }
    return (pCount < eCount) ? pCount : eCount; // Karsit hidrojen sayisini döndür.
}

// Oyuncunun hareketini kontrol eden fonksiyon.
int movePlayer(int *playerX, int *playerY, int startX, int startY, char **map, char collected[], int *collectedCount, int *score) {
    char a; // Klavye girdisi için degisken.
    int dx = 0, dy = 0; // Hareket yönünü belirler.

    a = getch(); // Klavye girdisini alir.
    switch (a) {
        case 72: dx = -1; break; // Yukari ok.
        case 80: dx = 1;  break; // Asagi ok.
        case 75: dy = -1; break; // Sol ok.
        case 77: dy = 1;  break; // Sag ok.
        default: return -1;      // Geçersiz tus.
    }

    int newX = *playerX + dx; // Yeni X koordinati
    int newY = *playerY + dy; // Yeni Y koordinati.

    if (newX >= 0 && newX < ROWS && newY >= 0 && newY < COLS) {
        char cell = map[newX][newY]; // Hedef hücre.
        if (cell == 'C' || cell == 'K') { // Cikis noktasina ulasildi veya Karadelik.
            map[*playerX][*playerY] = (*playerX == startX && *playerY == startY) ? 'G' : '0';
            map[newX][newY] = 'X';
            *playerX = newX;
            *playerY = newY;
            return (cell == 'C') ? 1 : 2; // Cikisa ulastiysa 1, karadelige dustuyse 2 döndür.
        } else if (cell == '0' || cell == 'G' || cell == 'P' || cell == 'p' || cell == 'E' || cell == 'e') {
            if ((cell == 'P' || cell == 'p' || cell == 'E' || cell == 'e') && *collectedCount < MAX_PARTICLES) {
                collected[*collectedCount] = cell; // Parcacigi topla.
                (*collectedCount)++; // Toplanan parcacigi sayisini artir.
            }
            annihilateParticles(collected, collectedCount, score); // Parcaciklari yok et.
            map[*playerX][*playerY] = (*playerX == startX && *playerY == startY) ? 'G' : '0'; // Eski konumu bosalt.
            map[newX][newY] = 'X'; // Yeni konuma tasi.
            *playerX = newX;
            *playerY = newY;

             return 0; // Hareket basarili.
        }
    }
    return -1; // Geçersiz hareket.
}

// Harita menüsünü yazdiran fonksiyon.
void printMenu() {
    printf("Harita Menusu:\n");
    printf("\n");
    printf("1. Harita\n");
    printf("1110P0e0p010110\n"); // Harita örnegi.
    printf("10p01E1010000Kp\n");
    printf("1X1010100K1011P\n");
    printf("00P0p0000000000\n");
    printf("0110KC101001010\n");
    printf("000010p000100e0\n");
    printf("011p001P010E001\n\n");
    printf("\n");
    printf("2. Harita\n");
    printf("111111111111111\n");
    printf("10p00E010900001\n");
    printf("100000100000001\n");
    printf("10P0p0000C000e1\n");
    printf("1110K0000000001\n");
    printf("10X00010p000E01\n");
    printf("111111111111111\n");
    printf("\n");
    printf("3. Harita\n");
    printf("1110E00100001P0\n");
    printf("E00000C00100000\n");
    printf("10e000000001000\n");
    printf("000100100K000p0\n");
    printf("1000001e0000000\n");
    printf("0X0100000E1100K\n");
    printf("p00100100000000\n");
    printf("\n");
}

// Kullanici kaydetme fonksiyonu.
void saveUser(User user) {
    FILE *file = fopen("users.dat", "ab"); // Kullanici dosyasini yazma modunda açar.
    if (file == NULL) {
        fprintf(stderr, "Dosya açilamadi\n"); // Dosya acilamazsa hata verir ve cikar.
        exit(1);
    }
    fwrite(&user, sizeof(User), 1, file); // Kullanici bilgilerini dosyaya yazar.
    fclose(file); // Dosyayi kapatir.
}

// Kullanici varligini kontrol eden fonksiyon.
int isUserExists(const char *username) {
    User user;
    FILE *file = fopen("users.dat", "rb"); // Kullanici dosyasini okuma modunda açar.
    if (file == NULL) {
        return 0; // Dosya yoksa, Kullanici da yoktur.
    }

    while(fread(&user, sizeof(User), 1, file)) { // Dosyadan Kullanici okur.
        if (strcmp(user.username, username) == 0) {
            fclose(file); // Kullanici bulunduysa dosyayi kapatir ve 1 döndürür.
            return 1;
        }
    }

    fclose(file); // Kullanici bulunamadiysa dosyayi kapatir ve 0 döndürür.
    return 0;
}

// Hesap olusturma fonksiyonu.
void createAccount() {
    User user;
    printf("\nKullanici adi: ");
    scanf("%s", user.username); // Kullanici adini alir.

    if (isUserExists(user.username)) {
        printf("Bu kullanici adi zaten alinmis.\n"); // Kullanici adi alinmissa mesaj verir.
        return;
    }

    printf("Isim: ");
    scanf("%s", user.firstName); // isim alir.
    printf("Soy isim: ");
    scanf("%s", user.lastName); // Soyisim alir.
    printf("Sifre: ");
    scanf("%s", user.password); // Sifre alir.

    saveUser(user); // Kullanici kaydeder.
    printf("Hesap basariyla olusturuldu.\n"); 
}

// Giris yapma fonksiyonu.
int login(char *username) {  // username parametresi eklendi.
    char password[50]; // Sifre için degisken.
    User user;

    printf("\nKullanici adi: ");
    scanf("%s", username); // Kullanici adini alir.
    printf("Sifre: ");
    scanf("%s", password); // Sifreyi alir.

    FILE *file = fopen("users.dat", "rb"); // Kullanici dosyasini okuma modunda açar.
    if (file == NULL) {
        printf("Kullanici bulunamadi.\n"); // Dosya yoksa kullanici da yoktur.
        return 0;
    }

    while(fread(&user, sizeof(User), 1, file)) { // Dosyadan kullanici okur.
        if (strcmp(user.username, username) == 0 && strcmp(user.password, password) == 0) {
            fclose(file); // Dogru kullanici bilgileri girildiyse dosyayi kapatir ve 1 döndürür.
            return 1;
        }
    }

    fclose(file); // Bilgiler yanlissa dosyayi kapatir ve 0 döndürür.
    printf("Kullanici adi veya Sifre yanlis.\n"); // Hatali giris mesaji verir.
    return 0;
}

// Partikül toplama fonksiyonu.
void collectParticle(char collected[], int *count, char particle) {
    if (*count < MAX_PARTICLES) { // Maksimum parcacik sayisini asmamissa.
        collected[(*count)++] = particle; // Parcacigi toplar ve sayaci artirir.
    }
}

// Oyuncunun otomatik hareketini saglayan fonksiyon.
int moveAutomatically(char **map, int *playerX, int *playerY, char collected[], int *collectedCount) {
    int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}}; // Hareket yönleri (yukari, asagi, sol, sag).
    int foundMove = 0; // Hareket bulunup bulunmadigini takip eder.
    int bestDx = 0, bestDy = 0; // En iyi hareket yönü.
    int i;

    for (i = 0; i < 4; i++) {
        int newX = *playerX + directions[i][0]; // Yeni X koordinati.
        int newY = *playerY + directions[i][1]; // Yeni Y koordinati.

        if (newX >= 0 && newX < ROWS && newY >= 0 && newY < COLS) {
            char cell = map[newX][newY]; // Hedef hücre.
            if (cell != '1' && cell != 'K') { // '1' (Duvar) ve 'K' (Karadelik) hariç hareket et.
                if (cell == 'C') { // Cikisa ulasildi.
                    map[*playerX][*playerY] = '0'; // Mevcut konumu bosalt.
                    *playerX = newX;
                    *playerY = newY;
                    map[*playerX][*playerY] = 'X'; // Kullanicinin Cikis hücresine tasi.
                    return 1; // Oyunu bitir.
                } else if (cell == 'P' || cell == 'p' || cell == 'E' || cell == 'e') {
                    collectParticle(collected, collectedCount, cell); // Parcacigi topla.
                }
                bestDx = directions[i][0]; // En iyi hareket yönünü belirle.
                bestDy = directions[i][1];
                foundMove = 1; // Hareket bulundu.
            }
        }
    }

    if (!foundMove) {
        return -1; // Hareket edilemez durum.
    }

    map[*playerX][*playerY] = '0'; // Mevcut konumu bosalt.
    *playerX += bestDx; // Yeni konuma tasi.
    *playerY += bestDy;
    map[*playerX][*playerY] = 'X'; // Kullanicini yeni konuma yerlestir.

    return 0; // Hareket basarili.
}

// Skoru hesaplayan fonksiyon.
int calculateScore(int antiHydrogenCount, int timeRemaining) {
    return ROWS * COLS * antiHydrogenCount * timeRemaining; // Yeni skor hesaplama formülü.
}

// Oyunun otomatik olarak baslatilmasi için fonksiyon.
void startGameAutomatically(const char *username) {
    char **map; // Harita için isaretçi.
    int playerX, playerY; // Oyuncunun X ve Y koordinatlari.
    char collected[MAX_PARTICLES]; // Toplanan parçaciklar.
    int collectedCount = 0, score = 0; // Toplanan parçacik sayisi ve skor.
    time_t startTime; // Oyunun baslama zamani.
    int isGameRunning = 1; // Oyunun calisip calismadigini takip eder.

    // Harita seçimi ve yükleme.
    int modeChoice, mapChoice; // Mod ve harita seçimi için degiskenler.
    printf("Otomatik Mod:\n");
    printf("1. Hazir Haritalarda Oyna\n");
    printf("2. Kendi Haritanda Oyna\n");
    printf("Seciminiz: ");
    scanf("%d", &modeChoice); // Kullanicidan mod seçimini alir.

    char filename[50]; // Dosya adi için degisken.
    if (modeChoice == 1) {
        printMenu(); // Harita menüsünü yazdirir.
        printf("Lutfen oynamak istediginiz harita numarasini seciniz (1, 2 veya 3): ");
        scanf("%d", &mapChoice); // Kullanicidan harita seçimini alir.
        sprintf(filename, "harita%d.txt", mapChoice); // Seçilen haritanin dosya adini olusturur.
    } else if (modeChoice == 2) {
        printf("Lutfen oynamak istediginiz haritanin dosya adini girin (orn: mymap.txt): ");
        scanf("%s", filename); // Kullanicidan harita dosya adini alir.
    } else {
        printf("Gecersiz secim. Otomatik Mod'dan cikiliyor.\n"); // Geçersiz seçim mesaji verir.
        return;
    }

    loadMap(&map, filename); // Haritayi yükler.

    if (!findPlayer(&playerX, &playerY, map)) {
        printf("Kullanici veya harita bulunamadi!\n"); // Kullanici veya harita bulunamazsa mesaj verir.
        int i;
        for (i = 0; i < ROWS; i++) {
            free(map[i]); // Bellek temizligi yapar.
        }
        free(map); // Bellek temizligi yapar.
        return;
    }

    startTime = time(NULL); // Baslangic zamanini kaydeder.

    while (isGameRunning) {
        system("cls"); // Ekrani temizler.
        printMap(map); // Haritayi yazdirir.
        printCollectedParticles(collected, collectedCount, score); // Toplanan parcaciklari ve skoru yazdirir.
        int timeRemaining = printTimeRemaining(startTime); // Kalan süreyi yazdirir.

        if (kbhit()) {
            char key = getch(); // Klavye girdisini okur.
            if (key == ESC) {
                printf("\nOyunu Sonlandirdiniz.\n");
                break;  // Oyun döngüsünden cikar.
            }
        }

        int result = moveAutomatically(map, &playerX, &playerY, collected, &collectedCount); // Oyuncuyu otomatik hareket ettirir.
        if (result == 1) {
            system("cls"); // Ekrani temizler.
            printMap(map); // Haritayi yazdirir.
            int antiHydrogenCount = calculateAntiHydrogen(collected, collectedCount); // Karsit hidrojen sayisini hesaplar.
            score = calculateScore(antiHydrogenCount, timeRemaining); // Skoru hesaplar.
            printf("\nCikisa Ulasildi! %d adet karsit hidrojen madde uretildi!\nToplam Skorun: %d \n", antiHydrogenCount, score); // Basari mesaji verir.
            saveScore(username, score); // Skoru kaydeder.
            isGameRunning = 0; // Oyunu bitirir.
        } else if (result == -1) {
            printf("\nHareket Edilemiyor! Oyunu Kaybettiniz!\n"); // Hareket edilemez durumda oldugunda mesaj verir.
            isGameRunning = 0; // Oyunu bitirir.
        }
        sleep(1);  // Oyunun hizini kontrol etmek için.
    }

    int i;
    // Oyun sonrasi temizlik.
    for (i = 0; i < ROWS; i++) {
        free(map[i]); // Bellek temizligi yap
                free(map); // Bellegi serbest birakir.
    }
}

// Manuel modda oyunun baslatilmasi için fonksiyon.
void startGameManually(const char *username) {
    char **map; // Harita için iþaretçi.
    int playerX, playerY, startX, startY; // Oyuncunun ve baslangic noktasinin X ve Y koordinatlarý.
    char collected[MAX_PARTICLES]; // Toplanan parcaciklar.
    int collectedCount = 0, score = 0; // Toplanan parcacik sayisi ve skor.
    time_t startTime; // Oyunun baslama zamani.
    int isGameRunning = 1; // Oyunun calisip calismadigini kontrol eden bayrak misali.
    int i;

    int modeChoice; // Mod seçimi için degisken.
    printf("Manuel Mod:\n");
    printf("1. Hazir Haritalarda Oyna\n");
    printf("2. Kendi Haritanda Oyna\n");
    printf("Seciminiz: ");
    scanf("%d", &modeChoice); // Kullanicidan mod seçimini alir.

    char filename[50]; // Dosya adi için degisken.
    if (modeChoice == 1) {
        printMenu(); // Harita menüsünü yazdirir.
        printf("Lutfen oynamak istediginiz harita numarasini seciniz (1, 2 veya 3): ");
        scanf("%d", &modeChoice); // Kullanicidan harita seçimini alýr.
        sprintf(filename, "harita%d.txt", modeChoice); // Seçilen haritanin dosya adini olusturur.
    } else if (modeChoice == 2) {
        printf("Lutfen oynamak istediginiz haritanin dosya adini girin (orn: mymap.txt): ");
        scanf("%s", filename); // Kullanicidan harita dosya adini alir.
    } else {
        printf("Gecersiz secim. Manuel Mod'dan cikiliyor.\n"); // Geçersiz seçim mesaji verir.
        return;
    }

    loadMap(&map, filename); // Haritayi yükler.

    if (!findPlayer(&playerX, &playerY, map)) {
        printf("Kullanici veya harita bulunamadi!\n"); // Kullanici veya harita bulunamazsa mesaj verir.

        for (i = 0; i < ROWS; i++) {
            free(map[i]); // Bellek temizligi yapar.
        }
        free(map); // Bellek temizligi yapar.
        return;
    }

    startX = playerX; // Baslangic X koordinatini ayarlar.
    startY = playerY; // Baslangic Y koordinatini ayarlar.
    startTime = time(NULL); // Baslangic zamanini kaydeder.

    while (isGameRunning) {
        system("cls"); // Ekrani temizler.
        printMap(map); // Haritayi yazdirir.
        printCollectedParticles(collected, collectedCount, score); // Toplanan parcaciklari ve skoru yazdirir.
        int timeRemaining = printTimeRemaining(startTime); // Kalan süreyi yazdirir.

        if (difftime(time(NULL), startTime) >= GAME_DURATION) {
            printf("\nSure Bitti, Oyunu Kaybettiniz!\n"); // Süre bittiginde mesaj verir.
            isGameRunning = 0; // Oyunu bitirir.
        } else {
            int moveResult = movePlayer(&playerX, &playerY, startX, startY, map, collected, &collectedCount, &score); // Oyuncuyu hareket ettirir.
            if (moveResult == 1 || moveResult == 2) {
                system("cls"); // Ekrani temizler.
                printMap(map); // Haritayi yazdirir.
                if (moveResult == 1) { // Eger Cikisa ulasilirsa.
                    int antiHydrogenCount = calculateAntiHydrogen(collected, collectedCount); // Karsit hidrojen sayisini hesaplar.
                    score = calculateScore(antiHydrogenCount, timeRemaining); // Skoru hesaplar.
                    printf("\nCikisa Ulasildi! %d adet karsit hidrojen madde uretildi!\nToplam Skorun: %d \n", antiHydrogenCount, score); // Basari mesaji verir.
                } else {
                    printf("\nKaradelige Dustunuz! Oyunu Kaybettiniz!\n"); // Karadelige düsülürse mesaj verir.
                }
                saveScore(username, score); // Skoru kaydeder.
                isGameRunning = 0; // Oyunu bitirir.
            }
        }
    }

    for (i = 0; i < ROWS; i++) {
        free(map[i]); // Bellek temizligi yapar.
    }
    free(map); // Bellek temizligi yapar.
}

// Oyun modlarini gösteren fonksiyon.
void displayGameModes(const char *username) {
    int modeChoice; // Mod seçimi için degisken.
    printf("\nOyunu Hangi Modda Oynamak istersiniz?\n");
    printf("1. Manuel Mod\n");
    printf("2. Otomatik Mod\n");
    printf("Seciminiz: ");
    scanf("%d", &modeChoice); // Kullanicidan mod seçimini alir.

    switch(modeChoice) {
        case 1:
            printf("\nManuel Mod Secildi\n\n");
            startGameManually(username); // Manuel modu baslatir.
            break;
        case 2:
            printf("\nOtomatik Mod seçildi.\n\n");
            startGameAutomatically(username); // Otomatik modu baslatir.
            break;
        default:
            printf("Geçersiz seçim. Lütfen tekrar deneyin.\n"); // Geçersiz seçim mesaji verir.
    }
}

// Oyun menüsünü gösteren fonksiyon.
void displayGameMenu(const char *username) {
    int choice; // Seçim için degisken.
    do {
        printf("\n******* Labirent Oyun Menu *******\n");
        printf("1. Oyuna Basla\n");
        printf("2. Skor Tablosu\n");
        printf("3. Oyun Hakkinda\n");
        printf("4. Cikis\n");
        printf("Seciminiz: ");
 scanf("%d", &choice); // Kullanicidan seçim alir.

        switch(choice) {
            case 1:
                displayGameModes(username); // Oyun modlarini gösterir.
                break;
            case 2:
                printf("Skor tablosu...\n");
                displayScoreboard(); // Skor tablosunu gösterir.
                break;
            case 3:
                printf("\n\nOyun Nasil Oynanir?\n\n");
                // Oyunun nasil oynanacagina dair bilgileri gösterir.
                printf("\nGiris Bilgileri:\n");
                printf("\n\nOyun ilk basladiginda Kullanicidan Kayit olmasini daha sonra ise Giris yapmasi isteniliyor. Kullanici oyuna giris\nyaptiginda 'Oyuna Basla' secenegi ile oyuna baslar.\n\n");
                printf("Kullanici oyuna basla dediyinde oyun 2 kisimdan olusuyor. Manuel ve Otomatik Modlari. Manuel mod kisminde kullanici\nklavyedeki ok tuslari ile oyunu oynuyor. Otomatik modda ise oyunda kullanici labirent matrisinde geziyor ve\natom parcaciklarini toplayarak cikisa dogru gidiyor ve oyun bitiyor\n\n");
                printf("Oyun Karsit Hidrojen Uretme oyunudur. Bir Labirent var. Kullanici bir matrislabirentinde G (Giris) noktasindan baslayip labirentde atom parçaciklarini toplayarak (C) (Cikis) dogru gitmelidir. \n");
                printf("\n\nLabirentdeki atom parcaciklar\np -> p- \nP -> p+ \ne-> e- \nE -> e+ \n\nBir karsit Hidrojen uretebilmek icin kullanicinin elinde bir karsit Protonla (p) bir karsit elektron (E) olmalidir. \n");
                printf("\nOyunda Kullanici Giris (G) basliyor Cikis (C) a ulasinca oyun bitiyor. Kullanici Eger labirent icerisinde\nKaradelik (K) duserse oyun sonlanir ve kullanici oyunu kaybeder.\n\n");
                printf("\nKullanici oyundan klavyedeki ESC butonu ile oyunu sonlandirabilir. Oyun 60 saniye-dir. Eger 60 saniye icerisinde\nKullanici oyunu bitiremezse sure biter ve oyun sonlanir. \n\n");
                break;
            case 4:
                // Oyundan cikis secenegi.
                break;
            default:
                printf("Geçersiz seçim. Lutfen tekrar deneyin.\n"); // Geçersiz seçim için uyari mesaji.
        }
    } while(choice != 4); // Kullanici cikis yapana kadar menüyü göstermeye devam eder.
}

// Giris menüsünü gösteren fonksiyon.
void displayLoginMenu() {
    int choice; // Seçim için degisken.
    char username[50];  // Kullanici adi için degisken.

    do {
        printf("\n******* Labirent Giris Menu *******\n");
        printf("1. Giris Yap\n");
        printf("2. Kayit Ol\n");
        printf("3. Cikis\n");
        printf("Seciminiz: ");
        scanf("%d", &choice); // Kullanicidan seçim alir.

        switch(choice) {
            case 1:
                if (login(username)) { 
                    displayGameMenu(username); // Kullanici giris yaparsa oyun menüsünü gösterir.
                }
                break;
            case 2:
                createAccount(); // Yeni kullanici kaydi yapar.
                break;
            case 3:
                printf("\nOyundan Cikis Yaptiniz\n"); // Oyundan cikis mesaji.
                break;
            default:
                printf("Geçersiz seçim. Lutfen tekrar deneyin.\n"); // Geçersiz seçim için uyari mesaji.
        }
    } while(choice != 3); // Kullanici cikis yapana kadar menüyü göstermeye devam eder.
}
       
	   
	int main() {
		
    displayLoginMenu(); // Giris menüsünü gösterir.
    
    return 0; // Programi Sonlandirir.
    
}
