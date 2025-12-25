#include <stdio.h>
#include <time.h>
#include <windows.h>
#include <conio.h>
#include <string.h>

/* ================= UTIL ================= */
int totalDetik(int h, int m, int s) {
    return h*3600 + m*60 + s;
}

void swapPreset(char a[], char b[],
                int *h1, int *m1, int *s1,
                int *h2, int *m2, int *s2) {
    char tmp[30];
    int t;

    strcpy(tmp, a); strcpy(a, b); strcpy(b, tmp);

    t=*h1; *h1=*h2; *h2=t;
    t=*m1; *m1=*m2; *m2=t;
    t=*s1; *s1=*s2; *s2=t;
}

void sortByName(char name[][30], int h[], int m[], int s[], int count) {
	int i;
	int j;
    for (i=0;i<count-1;i++)
        for (j=i+1;j<count;j++)
            if (strcmp(name[i], name[j]) > 0)
                swapPreset(name[i], name[j],
                           &h[i], &m[i], &s[i],
                           &h[j], &m[j], &s[j]);
}

void sortByDuration(char name[][30], int h[], int m[], int s[], int count) {
	int i;
	int j;
    for (i=0;i<count-1;i++)
        for (j=i+1;j<count;j++)
            if (totalDetik(h[i],m[i],s[i]) >
                totalDetik(h[j],m[j],s[j]))
                swapPreset(name[i], name[j],
                           &h[i], &m[i], &s[i],
                           &h[j], &m[j], &s[j]);
}

int searchPreset(char name[][30], int count, char key[]) {
	int i;
    for (i=0;i<count;i++)
        if (strstr(name[i], key) != NULL)
            return i;
    return -1;
}

/* ================= ANGKA BESAR MENU ================= */
void printBigDigitRow(int d, int r) {
    const char *num[10][5] = {
        {" ¦¦¦¦ ","¦¦  ¦¦","¦¦  ¦¦","¦¦  ¦¦"," ¦¦¦¦ "},
        {"  ¦¦  "," ¦¦¦  ","  ¦¦  ","  ¦¦  "," ¦¦¦¦ "},
        {" ¦¦¦¦ ","    ¦¦"," ¦¦¦¦ ","¦¦    "," ¦¦¦¦ "},
        {" ¦¦¦¦ ","    ¦¦"," ¦¦¦¦ ","    ¦¦"," ¦¦¦¦ "},
        {"¦¦  ¦¦","¦¦  ¦¦"," ¦¦¦¦ ","    ¦¦","    ¦¦"},
        {" ¦¦¦¦ ","¦¦    "," ¦¦¦¦ ","    ¦¦"," ¦¦¦¦ "},
        {" ¦¦¦¦ ","¦¦    "," ¦¦¦¦ ","¦¦  ¦¦"," ¦¦¦¦ "},
        {" ¦¦¦¦ ","    ¦¦","   ¦¦ ","  ¦¦  "," ¦¦   "},
        {" ¦¦¦¦ ","¦¦  ¦¦"," ¦¦¦¦ ","¦¦  ¦¦"," ¦¦¦¦ "},
        {" ¦¦¦¦ ","¦¦  ¦¦"," ¦¦¦¦ ","    ¦¦"," ¦¦¦¦ "}
    };
    printf("%s", num[d][r]);
}

void bigDigitalMenu() {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    int h1=t->tm_hour/10, h2=t->tm_hour%10;
    int m1=t->tm_min/10,  m2=t->tm_min%10;

    system("cls");
    printf("JAM DIGITAL BESAR\n\n");
	
	int r;
    for (r=0;r<5;r++) {
        printBigDigitRow(h1,r); printf("   ");
        printBigDigitRow(h2,r); printf("     ");
        if (r==1||r==3) printf("::     ");
        else printf("       ");
        printBigDigitRow(m1,r); printf("   ");
        printBigDigitRow(m2,r);
        printf("\n");
    }
}

/* ================= JAM DIGITAL ================= */
void showClock() {
	int i;
    while (1) {
        time_t now=time(NULL);
        struct tm *t=localtime(&now);

        system("cls");
        printf("JAM DIGITAL\n%02d:%02d:%02d\n",
               t->tm_hour,t->tm_min,t->tm_sec);
        printf("\nTekan 0 untuk kembali");

        for(i=0;i<10;i++){
            if(kbhit() && getch()=='0') return;
            Sleep(100);
        }
    }
}

/* ================= STOPWATCH ================= */
void stopwatch() {
	int i;
	int j;
    int h = 0, m = 0, s = 0;
    int running = 0;

    int lap[50];
    int lapCount = 0;

    while (1) {
        system("cls");
        printf("STOPWATCH\n");
        printf("============================\n");
        printf("Waktu: %02d:%02d:%02d\n", h, m, s);
        printf("============================\n");
        printf("1 = Start\n");
        printf("2 = Pause\n");
        printf("3 = Lap\n");
        printf("4 = Sort Lap (Cepat -> Lama)\n");
        printf("5 = Tampilkan Lap\n");
        printf("6 = Sort Lap (Lambat -> Cepat)\n");
        printf("7 = Hapus Lap\n");
        printf("0 = Kembali ke Menu\n");
        printf("============================\n");

        if (kbhit()) {
            char cmd = getch();

            if (cmd == '0') return;

            else if (cmd == '1') running = 1;

            else if (cmd == '2') running = 0;

            else if (cmd == '3' && running && lapCount < 50) {
                lap[lapCount++] = h * 3600 + m * 60 + s;
            }

            else if (cmd == '4') {
                for (i = 0; i < lapCount - 1; i++)
                    for (j = i + 1; j < lapCount; j++)
                        if (lap[i] > lap[j]) {
                            int tmp = lap[i];
                            lap[i] = lap[j];
                            lap[j] = tmp;
                        }
            }

            else if (cmd == '6') {
                for (i = 0; i < lapCount - 1; i++)
                    for (j = i + 1; j < lapCount; j++)
                        if (lap[i] < lap[j]) {
                            int tmp = lap[i];
                            lap[i] = lap[j];
                            lap[j] = tmp;
                        }
            }

            else if (cmd == '5') {
                system("cls");
                printf("DAFTAR LAP:\n");
                for (i = 0; i < lapCount; i++)
                    printf("Lap %d : %d detik\n", i + 1, lap[i]);
                printf("\nTekan tombol apa saja...");
                getch();
            }

            else if (cmd == '7' && lapCount > 0) {
                int del;
                system("cls");
                printf("HAPUS LAP\n");
                for (i = 0; i < lapCount; i++)
                    printf("Lap %d : %d detik\n", i + 1, lap[i]);

                printf("\nMasukkan nomor lap yang dihapus: ");
                scanf("%d", &del);

                if (del >= 1 && del <= lapCount) {
                    for (i = del - 1; i < lapCount - 1; i++)
                        lap[i] = lap[i + 1];
                    lapCount--;
                }
            }
        }

        if (running) {
            Sleep(1000);
            s++;
            if (s == 60) { s = 0; m++; }
            if (m == 60) { m = 0; h++; }
        } else {
            Sleep(200);
        }
    }
}

/* ================= TIMER + PRESET ================= */
void timer() {
	int i;
    FILE *fp;
    char name[10][30], key[30], presetName[30];
    int h[10], m[10], s[10];
    int count = 0, pilih;

    /* INISIALISASI (FIX BUG) */
    for(i=0;i<10;i++){
        strcpy(name[i],"");
        h[i]=m[i]=s[i]=0;
    }

    /* BACA FILE AMAN */
    fp = fopen("preset_timer.txt","r");
    if(fp){
        while(count < 10 &&
              fscanf(fp,"%29s %d %d %d",
                     name[count], &h[count],
                     &m[count], &s[count]) == 4){
            count++;
        }
        fclose(fp);
    }

    system("cls");
    printf("TIMER\n");
    for(i=0;i<count;i++)
        printf("%d. %-15s %02d:%02d:%02d\n",
               i+1,name[i],h[i],m[i],s[i]);

    printf("%d. Sort nama\n",count+1);
    printf("%d. Sort durasi\n",count+2);
    printf("%d. Cari preset\n",count+3);
    printf("%d. Tambah preset\n",count+4);
    printf("%d. Hapus preset\n",count+5);
    printf("0. Kembali\nPilih: ");
    scanf("%d",&pilih);

    if(pilih==0) return;
    if(pilih==count+1){ sortByName(name,h,m,s,count); Sleep(700); return; }
    if(pilih==count+2){ sortByDuration(name,h,m,s,count); Sleep(700); return; }

    if(pilih==count+3){
        printf("Cari nama: "); scanf("%s",key);
        int idx = searchPreset(name,count,key);
        if(idx==-1){ printf("Tidak ditemukan"); Sleep(1000); return; }

        strcpy(presetName,name[idx]);
        int jam=h[idx], menit=m[idx], detik=s[idx];
        int run=0;

        while(1){
            system("cls");
            printf("TIMER - %s\n%02d:%02d:%02d\n",
                   presetName,jam,menit,detik);
            printf("\n1=Start  2=Pause  0=Menu");

            if(kbhit()){
                char c=getch();
                if(c=='0') return;
                if(c=='1') run=1;
                if(c=='2') run=0;
            }

            if(run){
                Sleep(1000);
                detik--;
                if(detik<0){detik=59;menit--;}
                if(menit<0){menit=59;jam--;}
            } else Sleep(200);

            if(jam==0&&menit==0&&detik==0){
                printf("\nSELESAI!");
                Sleep(1500);
                return;
            }
        }
    }

    if(pilih==count+4){
        printf("Nama (tanpa spasi): "); scanf("%s",presetName);
        printf("Jam: "); scanf("%d",&h[count]);
        printf("Menit: "); scanf("%d",&m[count]);
        printf("Detik: "); scanf("%d",&s[count]);

        fp=fopen("preset_timer.txt","a");
        fprintf(fp,"%s %d %d %d\n",
                presetName,h[count],m[count],s[count]);
        fclose(fp);
        return;
    }

    if(pilih==count+5){
        int del;
        printf("Hapus nomor: "); scanf("%d",&del);
        if(del>=1&&del<=count){
            fp=fopen("preset_timer.txt","w");
            for(i=0;i<count;i++)
                if(i!=del-1)
                    fprintf(fp,"%s %d %d %d\n",
                            name[i],h[i],m[i],s[i]);
            fclose(fp);
        }
        return;
    }
}

/* ================= MAIN ================= */
int main(){
    int pilih;
    do{
        bigDigitalMenu();
        printf("\nMENU\n");
        printf("1. Jam Digital\n");
        printf("2. Stopwatch\n");
        printf("3. Timer\n");
        printf("0. Keluar\nPilih: ");
        scanf("%d",&pilih);

        if(pilih==1) showClock();
        else if(pilih==2) stopwatch();
        else if(pilih==3) timer();

    }while(pilih!=0);

    return 0;
}

