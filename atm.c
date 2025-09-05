#include <stdio.h>
#include <stdlib.h>

/*
Tugas Iseng (iseng-iseng jadi program)
Nama         : Rafi Ahfa Fauzan
NPM          : 257006111017
Kelas        : Informatika - A
Nama Program : Bradenburg ATM
*/

/* Fungsi sleep berdasarkan sistem operasi */
#ifdef _WIN32
  #include <windows.h>
  #define sleep(x) Sleep(x * 1000);
#else
  #include <unistd.h>
  #define sleep(x) sleep(x);
#endif

/* deklarasi variable global */
int is_login = 0;
int percobaan_login = 3;
int saldo = 5000000;
int set_pin = 121212;

/* Array untuk menampung riwayat transaksi */
typedef struct{
  char jenis[50];
  int nominal;
} Transaksi;

Transaksi *riwayat;
int indeks = 0;
int tampung = 0;

/* Blok kode */
void catat_riwayat(char* jenis, int nominal){
  if(indeks >= tampung){
    tampung += 10;
    riwayat = realloc(riwayat, tampung * sizeof(Transaksi)); 
  }
  strcpy(riwayat[indeks].jenis, jenis);
  riwayat[indeks].nominal = nominal;
  indeks++;
}

void banner(){
  #ifdef _WIN32
    system("cls");
  #else
    system("clear");
  #endif
  printf("================================\n");
  printf("|        Bradenburg ATM        |\n");
  printf("|      ATM para kaum kanan     |\n");
  printf("================================\n\n");
}

void menu();
void login();

void backMenu(){
  char tanya;
  printf("\nKembali ke menu utama ? (y/n) : ");
  scanf("%s", &tanya);
  if(tanya == 'y'){
    menu();
  }
  else{
    exit(0);
  }
}

void info(){
  printf("\n====== Informasi Kartu ATM ======\n");
  printf("Nomor Kartu       : 257006111017\n");
  printf("Tanggal Pembuatan : 13 Juni 2025\n");
  printf("=================================\n");
  backMenu();
}

void balance(){
  printf("\nSaldo anda : Rp.%i", saldo);
  backMenu();
}

void withdraw(){
  int wd;
  printf("\nPenarikan tunai, silahkan masukkan nominal penarikan\n");
  printf("Saldo tersedia    : Rp.%i\n", saldo);
  printf("Nominal Penarikan : ");
  scanf("%i", &wd);
  if(wd > saldo){
    printf("\nMohon maaf, saldo anda tidak mencukupi !\n");
    sleep(2);
    menu();
  }
  else{
    int sisa;
    sisa = saldo - wd;
    saldo = sisa;
    catat_riwayat("Tarik Tunai", wd);
    printf("\nPenarikan tunai berhasil !\n");
    printf("Total Tarik Tunai : Rp.%i\n", wd);
    printf("Sisa Saldo        : Rp.%i\n", saldo);
    backMenu();
  }
}

void deposito(){
  int deposito;
  printf("\nDeposito, silahkan masukkan nominal uang yang akan disimpan\n");
  printf("Nominal Deposito : ");
  scanf("%i", &deposito);
  if(deposito <= 0){
    printf("\nNominal yang anda masukkan tidak valid !\n");
    sleep(1);
    menu();
  }
  else{
    int sisa;
    sisa = saldo + deposito;
    saldo = sisa;
    catat_riwayat("Deposito", deposito);
    printf("\nDeposito berhasil !");
    printf("\nSaldo anda : Rp.%i", saldo);
    backMenu();
  }
}

void history(){
  printf("\nRiwayat Transaksi anda :\n");
  printf("\nJenis Transaksi\t|  Nominal\n");
  printf("-----------------------------------\n");
  for(int i=0;i<indeks;i++){
    printf("%s\t|  Rp.%i\n", riwayat[i].jenis, riwayat[i].nominal);
  }
  backMenu();
}

void reset_pin(){
  int lama, baru, konfir;
  printf("\nMasukkan PIN lama : ");
  scanf("%i", &lama);
  printf("Masukkan PIN baru : "); 
  scanf("%i", &baru);
  printf("Konfirmasi PIN    : "); 
  scanf("%i", &konfir);
  if(lama == set_pin && baru == konfir){
    set_pin = baru;
    printf("\nPIN berhasil diubah, silahkan autentikasi kembali !\n");
    sleep(1);
    is_login = 0;
    login();
  }
  else if(lama != set_pin){
    printf("\nPIN lama tidak sesuai !, silahkan ulangi kembali!\n");
    reset_pin();
  }
  else if(baru != konfir){
    printf("\nPIN baru dengan konfirmasi tidak sesuai, silahkan ulangi kembali\n");
    reset_pin();
  }
  else{
    printf("\nPIN salah !, silahkan ulangi kembali\n");
    reset_pin();
  }
}

void menu(){
  banner();
  int choose;
  printf("1. Informasi Kartu ATM\n");
  printf("2. Cek Balance/Saldo\n");
  printf("3. Tarik Tunai\n");
  printf("4. Deposito\n");
  printf("5. Riwayat Transaksi (dalam pengembangan)\n");
  printf("6. Ubah PIN\n");
  printf("0. Logout (hapus sesi)\n");
  printf("\nMenu (1/6) > ");
  scanf("%i", &choose);
  
  switch(choose){
    case 1:
      info();
      break;
    case 2:
      balance();
      break;
    case 3:
      withdraw();
      break;
    case 4:
      deposito();
      break;
    case 5:
      history();
      break;
    case 6:
      reset_pin();
      break;
    case 0:
      printf("\nTerima kasih telah menggunakan layanan kami, semoga hari-hari anda menyenangkan !\n");
      exit(0);
    default:
      printf("\nOpsi pada menu tidak ada !");
      sleep(2);
      menu();
  }
}

void login(){
  banner();
  int pin;
  printf("Silahkan masukkan PIN\n");
  printf("PIN : ");
  scanf("%d", &pin);
  if(percobaan_login <= 0){
    printf("\nAnda telah mencapai batas maksimum percobaan login. Akun anda diblokir !\n");
    exit(1);
  }
  else{
    if(pin == set_pin){
      printf("\nPIN benar, anda akan diarahkan ke menu banking\n");
      sleep(2);
      is_login = 1;
      menu();
    }
    else{
      printf("\nPIN salah, Silahkan ulangi lagi ! (sisa percobaan : %i)\n", percobaan_login);
      percobaan_login -= 1;
      sleep(1);
      login();
    }
  }
}


int main(){
  if(is_login == 0){
    login();
  }else{
    menu();
  }
}