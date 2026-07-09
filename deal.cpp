#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>

using namespace std;

class SlotParkir{
public:
    string plat;
    string jenis;
    int tglMasuk;
    int blnMasuk;
    int thnMasuk;
    int jamMasuk;
    int menitMasuk;
    bool terisi;

    SlotParkir(){
        plat="";
        jenis="";
        tglMasuk=0;
        blnMasuk=0;
        thnMasuk=0;
        jamMasuk=0;
        menitMasuk=0;
        terisi=false;
    }
};

class Riwayat{
public:
    string plat;
    string jenis;
    string keterangan; // "Parkir Biasa" atau "Parkir Inap"
    int biaya;
};

// ==========================================
// FITUR PENITIPAN BARANG
// ==========================================
// Loker penitipan dibagi menjadi 3 ukuran:
// index 0 = Kecil, index 1 = Sedang, index 2 = Besar
// Masing-masing ukuran memiliki 20 slot loker.
// ==========================================

class SlotPenitipan{
public:
    string kodeTiket;
    string namaPenitip;
    string noHP;
    string namaBarang;
    string ukuran;
    int tglMasuk;
    int blnMasuk;
    int thnMasuk;
    int jamMasuk;
    int menitMasuk;
    bool terisi;

    SlotPenitipan(){
        kodeTiket="";
        namaPenitip="";
        noHP="";
        namaBarang="";
        ukuran="";
        tglMasuk=0;
        blnMasuk=0;
        thnMasuk=0;
        jamMasuk=0;
        menitMasuk=0;
        terisi=false;
    }
};

class RiwayatPenitipan{
public:
    string kodeTiket;
    string namaPenitip;
    string namaBarang;
    string ukuran;
    string keterangan; // "Penitipan Biasa" atau "Penitipan Lama"
    int biaya;
};

// ==========================================
// FUNGSI BANTU: DATA TARIF PENITIPAN BERDASARKAN UKURAN
// idxUkuran : 0=Kecil , 1=Sedang , 2=Besar
// ==========================================
string namaUkuranPenitipan(int idxUkuran){

    if(idxUkuran==0) return "Kecil";
    if(idxUkuran==1) return "Sedang";
    if(idxUkuran==2) return "Besar";

    return "Tidak diketahui";
}

int tarifPertamaPenitipan(int idxUkuran){

    if(idxUkuran==0) return 1000;
    if(idxUkuran==1) return 1500;
    if(idxUkuran==2) return 2000;

    return 0;
}

int tarifBerikutnyaPenitipan(int idxUkuran){

    if(idxUkuran==0) return 500;
    if(idxUkuran==1) return 750;
    if(idxUkuran==2) return 1000;

    return 0;
}

int tarifFlatHarianPenitipan(int idxUkuran){

    if(idxUkuran==0) return 8000;
    if(idxUkuran==1) return 12000;
    if(idxUkuran==2) return 18000;

    return 0;
}

int indexUkuranPenitipan(string ukuran){

    if(ukuran=="kecil" || ukuran=="Kecil") return 0;
    if(ukuran=="sedang" || ukuran=="Sedang") return 1;
    if(ukuran=="besar" || ukuran=="Besar") return 2;

    return -1;
}

// ==========================================
// FITUR MEMBER: KONSTANTA DISKON & POIN
// Pelanggan yang terdaftar sebagai member akan
// mendapatkan potongan harga setiap transaksi
// parkir maupun penitipan barang, serta mengumpulkan
// poin loyalitas (1 poin untuk setiap kelipatan
// Rp10.000 yang dibayarkan setelah diskon).
// ==========================================
const int DISKON_MEMBER_PERSEN=10;
const int RUPIAH_PER_POIN=10000;

bool noHPValid(string noHP){

    if(noHP.length()<9 || noHP.length()>15){
        return false;
    }

    for(int i=0;i<(int)noHP.length();i++){

        char c=noHP[i];

        if(c=='0' || c=='1' || c=='2' || c=='3' || c=='4' ||
           c=='5' || c=='6' || c=='7' || c=='8' || c=='9'){
            // karakter ke-i adalah digit, lanjut cek karakter berikutnya
            continue;
        }
        else{
            // ada karakter yang bukan digit -> nomor HP tidak valid
            return false;
        }
    }

    return true;
}

// ==========================================
// FUNGSI BANTU: KONVERSI ANGKA (int) MENJADI STRING
// Dibuat manual sebagai pengganti to_string(), karena
// to_string() kadang tidak dikenali oleh beberapa
// kompiler MinGW/TDM-GCC lama (contoh: Dev-C++ 5.11)
// meskipun sudah memakai standar C++11/17.
// ==========================================
string angkaKeString(int angka){

    if(angka==0){
        return "0";
    }

    bool negatif=false;

    if(angka<0){
        negatif=true;
        angka=-angka;
    }

    string hasil="";

    while(angka>0){

        int sisa=angka%10;
        char digit='0'+sisa;

        hasil=digit+hasil;

        angka=angka/10;
    }

    if(negatif){
        hasil="-"+hasil;
    }

    return hasil;
}

// ==========================================
// FUNGSI BANTU: MENGHITUNG TOTAL HARI SEJAK TAHUN 1
// (dipakai untuk menghitung selisih waktu parkir
//  yang bisa melewati bulan/tahun)
// ==========================================
long hitungTotalHari(int tgl,int bln,int thn){

    static int hariNormal[]={31,28,31,30,31,30,31,31,30,31,30,31};
    static int hariKabisat[]={31,29,31,30,31,30,31,31,30,31,30,31};

    long totalHari=0;

    for(int y=1;y<thn;y++){

        if((y%4==0 && y%100!=0) || (y%400==0))
            totalHari+=366;
        else
            totalHari+=365;
    }

    bool isKabisat=((thn%4==0 && thn%100!=0) || (thn%400==0));
    int *bulanArr=isKabisat?hariKabisat:hariNormal;

    for(int m=0;m<bln-1 && m<12;m++)
        totalHari+=bulanArr[m];

    totalHari+=tgl;

    return totalHari;
}

class Struk{
public:
    string transaksi;
    string jenis;
    string plat;
    int tglMasuk,blnMasuk,thnMasuk;
    int jamMasuk,menitMasuk;
    int tglKeluar,blnKeluar,thnKeluar;
    int jamKeluar,menitKeluar;
    int jam,menit;
    int biaya;
    string operatorParkir;
    string shift;
    string keterangan="Parkir Biasa";
    bool ada=false;
    bool inap=false;
    int hariInap=0;
    int sisaJam=0;
    int tarifInapPerHari=0;
    int biayaFlat=0;
    int biayaLebih=0;
    bool isMember=false;
    string kodeMember="";
    int biayaSebelumDiskon=0;
    int diskonPersen=0;

    void tampilkan(){

        cout<<"\n";
        cout<<"=====================================\n";
        cout<<"         STRUK PARKIR \n";
        cout<<"=====================================\n";
        cout<<"Jenis Transaksi : "<<transaksi<<endl;
        cout<<"Jenis Kendaraan : "<<jenis<<endl;
        cout<<"Plat Nomor      : "<<plat<<endl;
        cout<<"Tgl/Jam Masuk   : ";

        if(tglMasuk<10) cout<<"0";
        cout<<tglMasuk<<"/";
        if(blnMasuk<10) cout<<"0";
        cout<<blnMasuk<<"/"<<thnMasuk<<" ";
        if(jamMasuk<10) cout<<"0";
        cout<<jamMasuk<<":";
        if(menitMasuk<10) cout<<"0";
        cout<<menitMasuk<<endl;

        cout<<"Tgl/Jam Keluar  : ";
        if(tglKeluar<10) cout<<"0";
        cout<<tglKeluar<<"/";
        if(blnKeluar<10) cout<<"0";
        cout<<blnKeluar<<"/"<<thnKeluar<<" ";
        if(jamKeluar<10) cout<<"0";
        cout<<jamKeluar<<":";
        if(menitKeluar<10) cout<<"0";
        cout<<menitKeluar<<endl;

        cout<<"Lama Parkir     : "<<jam<<" Jam "<<menit<<" Menit"<<endl;
        cout<<"Keterangan      : "<<keterangan<<endl;

        if(inap){
            cout<<"Hari Penuh      : "<<hariInap<<" Hari x Rp "
                <<tarifInapPerHari<<" = Rp "<<biayaFlat<<endl;

            if(sisaJam>0){
                cout<<"Sisa Jam        : "<<sisaJam
                    <<" Jam = Rp "<<biayaLebih<<endl;
            }
        }

        if(isMember){
            cout<<"Subtotal        : Rp "<<biayaSebelumDiskon<<endl;
            cout<<"Diskon Member   : "<<diskonPersen<<"% (Kode "
                <<kodeMember<<")"<<endl;
        }

        cout<<"Biaya           : Rp "<<biaya<<endl;
        cout<<"-------------------------------------\n";
        cout<<"Operator        : "<<operatorParkir<<endl;
        cout<<"Shift           : "<<shift<<endl;
        cout<<"-------------------------------------\n";
        cout<<"Tarif parkir sudah termasuk pajak\n";
        cout<<"Hati-hati di jalan\n";
        cout<<"Terima kasih\n";
        cout<<"=====================================\n";
    }

    void simpan(){

        ofstream struk("struk.txt",ios::app);

        struk<<"=====================================\n";
        struk<<"         STRUK PARKIR \n";
        struk<<"=====================================\n";
        struk<<"Jenis Transaksi : "<<transaksi<<endl;
        struk<<"Jenis Kendaraan : "<<jenis<<endl;
        struk<<"Plat Nomor      : "<<plat<<endl;
        struk<<"Tgl/Jam Masuk   : "
             <<tglMasuk<<"/"<<blnMasuk<<"/"<<thnMasuk<<" "
             <<jamMasuk<<":"
             <<menitMasuk<<endl;
        struk<<"Tgl/Jam Keluar  : "
             <<tglKeluar<<"/"<<blnKeluar<<"/"<<thnKeluar<<" "
             <<jamKeluar<<":"
             <<menitKeluar<<endl;
        struk<<"Lama Parkir     : "
             <<jam<<" Jam "<<menit<<" Menit"<<endl;
        struk<<"Keterangan      : "<<keterangan<<endl;

        if(inap){
            struk<<"Hari Penuh      : "<<hariInap<<" Hari x Rp "
                 <<tarifInapPerHari<<" = Rp "<<biayaFlat<<endl;

            if(sisaJam>0){
                struk<<"Sisa Jam        : "<<sisaJam
                     <<" Jam = Rp "<<biayaLebih<<endl;
            }
        }

        if(isMember){
            struk<<"Subtotal        : Rp "<<biayaSebelumDiskon<<endl;
            struk<<"Diskon Member   : "<<diskonPersen<<"% (Kode "
                 <<kodeMember<<")"<<endl;
        }

        struk<<"Biaya           : Rp "<<biaya<<endl;
        struk<<"Operator        : "<<operatorParkir<<endl;
        struk<<"Shift           : "<<shift<<endl;
        struk<<"=====================================\n\n";

        struk.close();
    }

    void cetak(){
        tampilkan();
        simpan();
    }
};

// ==========================================
// STRUK UNTUK TRANSAKSI PENITIPAN BARANG
// ==========================================
class StrukPenitipan{
public:
    string kodeTiket;
    string namaPenitip;
    string noHP;
    string namaBarang;
    string ukuran;
    int tglMasuk,blnMasuk,thnMasuk;
    int jamMasuk,menitMasuk;
    int tglKeluar,blnKeluar,thnKeluar;
    int jamKeluar,menitKeluar;
    int jam,menit;
    int biaya;
    string operatorPenitipan;
    string shift;
    string keterangan="Penitipan Biasa";
    bool ada=false;
    bool lama=false;
    int hariLama=0;
    int sisaJam=0;
    int tarifFlatPerHari=0;
    int biayaFlat=0;
    int biayaLebih=0;
    bool isMember=false;
    string kodeMember="";
    int biayaSebelumDiskon=0;
    int diskonPersen=0;

    void tampilkan(){

        cout<<"\n";
        cout<<"=====================================\n";
        cout<<"       STRUK PENITIPAN BARANG \n";
        cout<<"=====================================\n";
        cout<<"Kode Tiket      : "<<kodeTiket<<endl;
        cout<<"Nama Penitip    : "<<namaPenitip<<endl;
        cout<<"No. HP          : "<<noHP<<endl;
        cout<<"Nama Barang     : "<<namaBarang<<endl;
        cout<<"Ukuran Loker    : "<<ukuran<<endl;
        cout<<"Tgl/Jam Masuk   : ";

        if(tglMasuk<10) cout<<"0";
        cout<<tglMasuk<<"/";
        if(blnMasuk<10) cout<<"0";
        cout<<blnMasuk<<"/"<<thnMasuk<<" ";
        if(jamMasuk<10) cout<<"0";
        cout<<jamMasuk<<":";
        if(menitMasuk<10) cout<<"0";
        cout<<menitMasuk<<endl;

        cout<<"Tgl/Jam Keluar  : ";
        if(tglKeluar<10) cout<<"0";
        cout<<tglKeluar<<"/";
        if(blnKeluar<10) cout<<"0";
        cout<<blnKeluar<<"/"<<thnKeluar<<" ";
        if(jamKeluar<10) cout<<"0";
        cout<<jamKeluar<<":";
        if(menitKeluar<10) cout<<"0";
        cout<<menitKeluar<<endl;

        cout<<"Lama Penitipan  : "<<jam<<" Jam "<<menit<<" Menit"<<endl;
        cout<<"Keterangan      : "<<keterangan<<endl;

        if(lama){
            cout<<"Hari Penuh      : "<<hariLama<<" Hari x Rp "
                <<tarifFlatPerHari<<" = Rp "<<biayaFlat<<endl;

            if(sisaJam>0){
                cout<<"Sisa Jam        : "<<sisaJam
                    <<" Jam = Rp "<<biayaLebih<<endl;
            }
        }

        if(isMember){
            cout<<"Subtotal        : Rp "<<biayaSebelumDiskon<<endl;
            cout<<"Diskon Member   : "<<diskonPersen<<"% (Kode "
                <<kodeMember<<")"<<endl;
        }

        cout<<"Biaya           : Rp "<<biaya<<endl;
        cout<<"-------------------------------------\n";
        cout<<"Operator        : "<<operatorPenitipan<<endl;
        cout<<"Shift           : "<<shift<<endl;
        cout<<"-------------------------------------\n";
        cout<<"Simpan tiket ini sebagai bukti\n";
        cout<<"pengambilan barang.\n";
        cout<<"Terima kasih\n";
        cout<<"=====================================\n";
    }

    void simpan(){

        ofstream struk("strukPenitipan.txt",ios::app);

        struk<<"=====================================\n";
        struk<<"       STRUK PENITIPAN BARANG \n";
        struk<<"=====================================\n";
        struk<<"Kode Tiket      : "<<kodeTiket<<endl;
        struk<<"Nama Penitip    : "<<namaPenitip<<endl;
        struk<<"No. HP          : "<<noHP<<endl;
        struk<<"Nama Barang     : "<<namaBarang<<endl;
        struk<<"Ukuran Loker    : "<<ukuran<<endl;
        struk<<"Tgl/Jam Masuk   : "
             <<tglMasuk<<"/"<<blnMasuk<<"/"<<thnMasuk<<" "
             <<jamMasuk<<":"
             <<menitMasuk<<endl;
        struk<<"Tgl/Jam Keluar  : "
             <<tglKeluar<<"/"<<blnKeluar<<"/"<<thnKeluar<<" "
             <<jamKeluar<<":"
             <<menitKeluar<<endl;
        struk<<"Lama Penitipan  : "
             <<jam<<" Jam "<<menit<<" Menit"<<endl;
        struk<<"Keterangan      : "<<keterangan<<endl;

        if(lama){
            struk<<"Hari Penuh      : "<<hariLama<<" Hari x Rp "
                 <<tarifFlatPerHari<<" = Rp "<<biayaFlat<<endl;

            if(sisaJam>0){
                struk<<"Sisa Jam        : "<<sisaJam
                     <<" Jam = Rp "<<biayaLebih<<endl;
            }
        }

        if(isMember){
            struk<<"Subtotal        : Rp "<<biayaSebelumDiskon<<endl;
            struk<<"Diskon Member   : "<<diskonPersen<<"% (Kode "
                 <<kodeMember<<")"<<endl;
        }

        struk<<"Biaya           : Rp "<<biaya<<endl;
        struk<<"Operator        : "<<operatorPenitipan<<endl;
        struk<<"Shift           : "<<shift<<endl;
        struk<<"=====================================\n\n";

        struk.close();
    }

    void cetak(){
        tampilkan();
        simpan();
    }
};

class Petugas;

class Admin{
public:

    bool loginAdmin(){

        string user,pass;

        cout<<"\n===== LOGIN ADMIN =====\n";

        cout<<"Username : ";
        cin>>user;

        cout<<"Password : ";
        cin>>pass;

        return(user=="a" && pass=="123");
    }

    void laporan(Petugas &p);
};

class DataPetugas{
public:
    string idPetugas;
    string username;
    string password;
    string shift;
    string jenis; // "Parkir" atau "Penitipan"
};

// ==========================================
// FITUR MEMBER: DATA KARTU LANGGANAN PELANGGAN
// Setiap member diidentifikasi lewat nomor HP
// (harus unik) dan memiliki kode member sendiri
// yang dibuat otomatis oleh sistem, mis. "MBR001".
// ==========================================
class DataMember{
public:
    string kodeMember;
    string namaMember;
    string noHP;
    int poin;
    int totalTransaksi;

    DataMember(){
        kodeMember="";
        namaMember="";
        noHP="";
        poin=0;
        totalTransaksi=0;
    }
};

class Petugas{

public:

    SlotParkir parkir[3][40];
    Riwayat dataRiwayat[100];
    Struk strukTerakhir;
    DataPetugas listPetugas[100];

    // ===== DATA UNTUK FITUR PENITIPAN BARANG =====
    SlotPenitipan penitipan[3][20];
    RiwayatPenitipan dataRiwayatPenitipan[100];
    StrukPenitipan strukPenitipanTerakhir;

    int jumlahRiwayatPenitipan=0;
    int totalBarangMasuk=0;
    int totalKecil=0;
    int totalSedang=0;
    int totalBesar=0;
    int totalPendapatanPenitipan=0;

    int jumlahRiwayat=0;
    int totalMasuk=0;
    int totalMotor=0;
    int totalMobil=0;
    int totalPendapatan=0;
    int jumlahPetugas=0;

    // ===== DATA UNTUK FITUR MEMBER =====
    DataMember listMember[100];
    int jumlahMember=0;
    int totalDiskonDiberikan=0;

    string petugasLoginAktif="";
    string shiftLoginAktif="";
    string jenisPetugasAktif=""; // "Parkir" atau "Penitipan"

    // ==========================================
    // MEMUAT DATA PETUGAS DARI FILE petugas.txt
    // ==========================================
    void loadPetugas(){

        jumlahPetugas=0;

        ifstream file("petugas.txt");

        if(!file) return;

        while(jumlahPetugas<100 &&
              getline(file,listPetugas[jumlahPetugas].idPetugas)){

            if(listPetugas[jumlahPetugas].idPetugas=="") continue;

            getline(file,listPetugas[jumlahPetugas].username);
            getline(file,listPetugas[jumlahPetugas].password);
            getline(file,listPetugas[jumlahPetugas].shift);
            getline(file,listPetugas[jumlahPetugas].jenis);

            jumlahPetugas++;
        }

        file.close();
    }

    // ==========================================
    // MENYIMPAN ULANG SELURUH DATA PETUGAS KE FILE
    // ==========================================
    void simpanPetugasFile(){

        ofstream file("petugas.txt");

        for(int i=0;i<jumlahPetugas;i++){

            file<<listPetugas[i].idPetugas<<endl;
            file<<listPetugas[i].username<<endl;
            file<<listPetugas[i].password<<endl;
            file<<listPetugas[i].shift<<endl;
            file<<listPetugas[i].jenis<<endl;
        }

        file.close();
    }

    // ==========================================
    // FITUR MEMBER: MEMUAT DATA MEMBER DARI member.txt
    // ==========================================
    void loadMember(){

        jumlahMember=0;

        ifstream file("member.txt");

        if(!file) return;

        while(jumlahMember<100 &&
              getline(file,listMember[jumlahMember].kodeMember)){

            if(listMember[jumlahMember].kodeMember=="") continue;

            getline(file,listMember[jumlahMember].namaMember);
            getline(file,listMember[jumlahMember].noHP);

            string poinStr,transaksiStr;
            getline(file,poinStr);
            getline(file,transaksiStr);

            listMember[jumlahMember].poin=atoi(poinStr.c_str());
            listMember[jumlahMember].totalTransaksi=atoi(transaksiStr.c_str());

            jumlahMember++;
        }

        file.close();
    }

    // ==========================================
    // FITUR MEMBER: MENYIMPAN ULANG SELURUH DATA MEMBER
    // ==========================================
    void simpanMemberFile(){

        ofstream file("member.txt");

        for(int i=0;i<jumlahMember;i++){

            file<<listMember[i].kodeMember<<endl;
            file<<listMember[i].namaMember<<endl;
            file<<listMember[i].noHP<<endl;
            file<<listMember[i].poin<<endl;
            file<<listMember[i].totalTransaksi<<endl;
        }

        file.close();
    }

    // ==========================================
    // FITUR MEMBER: MEMBUAT KODE MEMBER OTOMATIS
    // Format: "MBR" diikuti 3 digit nomor urut,
    // mis. MBR001, MBR002, dst.
    // ==========================================
    string buatKodeMemberBaru(){

        int nomorUrut=jumlahMember+1;
        string nomorStr=angkaKeString(nomorUrut);

        while(nomorStr.length()<3){
            nomorStr="0"+nomorStr;
        }

        return "MBR"+nomorStr;
    }

    // ==========================================
    // FITUR MEMBER: MENCARI MEMBER BERDASARKAN NO. HP
    // Mengembalikan index di listMember jika ditemukan,
    // atau -1 jika nomor HP tersebut bukan member.
    // ==========================================
    int cariMemberByHP(string noHP){

        loadMember();

        for(int i=0;i<jumlahMember;i++){

            if(listMember[i].noHP==noHP){
                return i;
            }
        }

        return -1;
    }

    // ==========================================
    // FITUR MEMBER: PENDAFTARAN MEMBER BARU
    // Bisa diakses oleh petugas (saat melayani
    // pelanggan) maupun pelanggan sendiri lewat
    // menu Pelanggan (pendaftaran mandiri).
    // ==========================================
    void daftarMember(){

        loadMember();

        if(jumlahMember>=100){
            cout<<"\nKuota member penuh, tidak bisa mendaftar lagi.\n";
            return;
        }

        cin.ignore(1000,'\n');

        DataMember baru;

        cout<<"\n===== DAFTAR MEMBER BARU =====\n";

        cout<<"Nama Lengkap : ";
        getline(cin,baru.namaMember);

        string noHP;

        cout<<"No. HP       : ";
        getline(cin,noHP);

        if(!noHPValid(noHP)){
            cout<<"\nNomor HP tidak valid! Harus 9-15 digit angka.\n";
            return;
        }

        for(int i=0;i<jumlahMember;i++){

            if(listMember[i].noHP==noHP){
                cout<<"\nNomor HP ini sudah terdaftar sebagai member "
                    <<listMember[i].kodeMember<<".\n";
                return;
            }
        }

        baru.noHP=noHP;
        baru.kodeMember=buatKodeMemberBaru();
        baru.poin=0;
        baru.totalTransaksi=0;

        listMember[jumlahMember]=baru;
        jumlahMember++;

        simpanMemberFile();

        cout<<"\nPendaftaran berhasil! Kode member Anda: "
            <<baru.kodeMember<<endl;
        cout<<"Tunjukkan/sebutkan nomor HP ini setiap bertransaksi\n";
        cout<<"untuk mendapatkan diskon "<<DISKON_MEMBER_PERSEN
            <<"% dan mengumpulkan poin.\n";
    }

    // ==========================================
    // FITUR MEMBER: MENAMBAH POIN SETELAH TRANSAKSI
    // idxMember : index member di listMember
    // biayaDibayar : nominal yang benar-benar dibayar
    //                (setelah diskon)
    // ==========================================
    void tambahPoinMember(int idxMember,int biayaDibayar){

        if(idxMember<0 || idxMember>=jumlahMember) return;

        listMember[idxMember].poin+=biayaDibayar/RUPIAH_PER_POIN;
        listMember[idxMember].totalTransaksi++;

        simpanMemberFile();
    }

    // ==========================================
    // FITUR MEMBER: MENAMPILKAN DAFTAR SELURUH MEMBER
    // ==========================================
    void tampilMember(){

        loadMember();

        if(jumlahMember==0){
            cout<<"\nBelum ada member terdaftar.\n";
            return;
        }

        cout<<"\n===== DAFTAR MEMBER =====\n";
        cout<<"---------------------------------------------------------\n";
        cout<<"No\tKode\tNama\tNo. HP\tPoin\tTransaksi\n";
        cout<<"---------------------------------------------------------\n";

        for(int i=0;i<jumlahMember;i++){

            cout<<i+1<<"\t"
                <<listMember[i].kodeMember<<"\t"
                <<listMember[i].namaMember<<"\t"
                <<listMember[i].noHP<<"\t"
                <<listMember[i].poin<<"\t"
                <<listMember[i].totalTransaksi<<endl;
        }

        cout<<"---------------------------------------------------------\n";
    }

    // ==========================================
    // ADMIN: HAPUS MEMBER
    // ==========================================
    void hapusMember(){

        loadMember();

        if(jumlahMember==0){
            cout<<"\nBelum ada data member.\n";
            return;
        }

        tampilMember();

        cin.ignore(1000,'\n');

        string cariKode;

        cout<<"\nMasukkan Kode Member yang akan dihapus : ";
        getline(cin,cariKode);

        bool ditemukan=false;

        for(int i=0;i<jumlahMember;i++){

            if(listMember[i].kodeMember==cariKode){

                ditemukan=true;

                for(int j=i;j<jumlahMember-1;j++){
                    listMember[j]=listMember[j+1];
                }

                jumlahMember--;

                simpanMemberFile();

                cout<<"\nMember dengan kode "<<cariKode
                    <<" berhasil dihapus.\n";

                break;
            }
        }

        if(!ditemukan)
            cout<<"\nKode member tidak ditemukan.\n";
    }

    // ==========================================
    // ADMIN: TAMBAH PETUGAS
    // ==========================================
    void tambahPetugas(){

        loadPetugas();

        if(jumlahPetugas>=100){
            cout<<"\nData petugas penuh!\n";
            return;
        }

        cin.ignore(1000,'\n');

        DataPetugas baru;

        cout<<"\n===== TAMBAH PETUGAS =====\n";

        cout<<"ID Petugas : ";
        getline(cin,baru.idPetugas);

        for(int i=0;i<jumlahPetugas;i++){
            if(listPetugas[i].idPetugas==baru.idPetugas){
                cout<<"ID Petugas sudah digunakan!\n";
                return;
            }
        }

        cout<<"Username   : ";
        getline(cin,baru.username);

        for(int i=0;i<jumlahPetugas;i++){
            if(listPetugas[i].username==baru.username){
                cout<<"Username sudah digunakan!\n";
                return;
            }
        }

        cout<<"Password   : ";
        getline(cin,baru.password);

        int pilihShift;

        cout<<"Pilih Shift Kerja :\n";
        cout<<"1. Pagi\n";
        cout<<"2. Siang\n";
        cout<<"3. Malam\n";
        cout<<"Pilih : ";
        cin>>pilihShift;

        if(pilihShift==1)
            baru.shift="Pagi";
        else if(pilihShift==2)
            baru.shift="Siang";
        else if(pilihShift==3)
            baru.shift="Malam";
        else
            baru.shift="Belum ditentukan";

        int pilihJenis;

        cout<<"Pilih Jenis Petugas :\n";
        cout<<"1. Petugas Parkir\n";
        cout<<"2. Petugas Barang (Penitipan)\n";
        cout<<"Pilih : ";
        cin>>pilihJenis;

        if(pilihJenis==1)
            baru.jenis="Parkir";
        else if(pilihJenis==2)
            baru.jenis="Penitipan";
        else{
            cout<<"Pilihan jenis tidak valid! Petugas dibatalkan.\n";
            return;
        }

        listPetugas[jumlahPetugas]=baru;
        jumlahPetugas++;

        simpanPetugasFile();

        cout<<"\nPetugas berhasil ditambahkan sebagai Petugas "
            <<baru.jenis<<".\n";
    }

    // ==========================================
    // ADMIN: HAPUS PETUGAS
    // ==========================================
    void hapusPetugas(){

        loadPetugas();

        if(jumlahPetugas==0){
            cout<<"\nBelum ada data petugas.\n";
            return;
        }

        cout<<"\n===== DAFTAR PETUGAS =====\n";

        for(int i=0;i<jumlahPetugas;i++){

            cout<<i+1<<". ID: "<<listPetugas[i].idPetugas
                <<" | Username: "<<listPetugas[i].username
                <<" | Shift: "<<listPetugas[i].shift
                <<" | Jenis: "<<listPetugas[i].jenis<<endl;
        }

        cin.ignore(1000,'\n');

        string cariId;

        cout<<"\nMasukkan ID Petugas yang akan dihapus : ";
        getline(cin,cariId);

        bool ditemukan=false;

        for(int i=0;i<jumlahPetugas;i++){

            if(listPetugas[i].idPetugas==cariId){

                ditemukan=true;

                for(int j=i;j<jumlahPetugas-1;j++){
                    listPetugas[j]=listPetugas[j+1];
                }

                jumlahPetugas--;

                simpanPetugasFile();

                cout<<"\nPetugas dengan ID "<<cariId
                    <<" berhasil dihapus.\n";

                break;
            }
        }

        if(!ditemukan)
            cout<<"\nID Petugas tidak ditemukan.\n";
    }

    // ==========================================
    // ADMIN: EDIT DATA PETUGAS
    // ==========================================
    void editPetugas(){

        loadPetugas();

        if(jumlahPetugas==0){
            cout<<"\nBelum ada data petugas.\n";
            return;
        }

        cout<<"\n===== DAFTAR PETUGAS =====\n";

        for(int i=0;i<jumlahPetugas;i++){

            cout<<i+1<<". ID: "<<listPetugas[i].idPetugas
                <<" | Username: "<<listPetugas[i].username
                <<" | Shift: "<<listPetugas[i].shift
                <<" | Jenis: "<<listPetugas[i].jenis<<endl;
        }

        cin.ignore(1000,'\n');

        string cariId;

        cout<<"\nMasukkan ID Petugas yang akan diedit : ";
        getline(cin,cariId);

        int idxDitemukan=-1;

        for(int i=0;i<jumlahPetugas;i++){

            if(listPetugas[i].idPetugas==cariId){
                idxDitemukan=i;
                break;
            }
        }

        if(idxDitemukan==-1){
            cout<<"\nID Petugas tidak ditemukan.\n";
            return;
        }

        cout<<"\nData saat ini:\n";
        cout<<"Username : "<<listPetugas[idxDitemukan].username<<endl;
        cout<<"Shift    : "<<listPetugas[idxDitemukan].shift<<endl;
        cout<<"Jenis    : "<<listPetugas[idxDitemukan].jenis<<endl;

        int pilihEdit;

        cout<<"\nApa yang ingin diubah?\n";
        cout<<"1. Username\n";
        cout<<"2. Password\n";
        cout<<"3. Shift\n";
        cout<<"4. Jenis Petugas (Parkir/Penitipan)\n";
        cout<<"5. Batal\n";
        cout<<"Pilih : ";
        cin>>pilihEdit;

        cin.ignore(1000,'\n');

        if(pilihEdit==1){

            string usernameBaru;

            cout<<"Username baru : ";
            getline(cin,usernameBaru);

            bool dipakai=false;

            for(int i=0;i<jumlahPetugas;i++){

                if(i!=idxDitemukan &&
                   listPetugas[i].username==usernameBaru){

                    dipakai=true;
                    break;
                }
            }

            if(dipakai){
                cout<<"Username sudah digunakan petugas lain!\n";
                return;
            }

            listPetugas[idxDitemukan].username=usernameBaru;

            cout<<"\nUsername berhasil diubah.\n";
        }
        else if(pilihEdit==2){

            string passwordBaru;

            cout<<"Password baru : ";
            getline(cin,passwordBaru);

            listPetugas[idxDitemukan].password=passwordBaru;

            cout<<"\nPassword berhasil diubah.\n";
        }
        else if(pilihEdit==3){

            int pilihShift;

            cout<<"Pilih Shift Kerja Baru :\n";
            cout<<"1. Pagi\n";
            cout<<"2. Siang\n";
            cout<<"3. Malam\n";
            cout<<"Pilih : ";
            cin>>pilihShift;

            if(pilihShift==1)
                listPetugas[idxDitemukan].shift="Pagi";
            else if(pilihShift==2)
                listPetugas[idxDitemukan].shift="Siang";
            else if(pilihShift==3)
                listPetugas[idxDitemukan].shift="Malam";
            else
                listPetugas[idxDitemukan].shift="Belum ditentukan";

            cout<<"\nShift berhasil diubah.\n";
        }
        else if(pilihEdit==4){

            int pilihJenis;

            cout<<"Pilih Jenis Petugas Baru :\n";
            cout<<"1. Petugas Parkir\n";
            cout<<"2. Petugas Barang (Penitipan)\n";
            cout<<"Pilih : ";
            cin>>pilihJenis;

            if(pilihJenis==1)
                listPetugas[idxDitemukan].jenis="Parkir";
            else if(pilihJenis==2)
                listPetugas[idxDitemukan].jenis="Penitipan";
            else{
                cout<<"Pilihan tidak valid! Jenis tidak diubah.\n";
                return;
            }

            cout<<"\nJenis petugas berhasil diubah.\n";
        }
        else{
            cout<<"\nPerubahan dibatalkan.\n";
            return;
        }

        simpanPetugasFile();
    }

    bool loginPetugas(){

        string user,pass;

        cout<<"\n===== LOGIN PETUGAS =====\n";

        cout<<"Username : ";
        cin>>user;

        cout<<"Password : ";
        cin>>pass;

        loadPetugas();

        for(int i=0;i<jumlahPetugas;i++){

            if(listPetugas[i].username==user &&
               listPetugas[i].password==pass){

                petugasLoginAktif=listPetugas[i].idPetugas;
                shiftLoginAktif=listPetugas[i].shift;
                jenisPetugasAktif=listPetugas[i].jenis;

                cout<<"\nLogin berhasil. Selamat bekerja, ID "
                    <<petugasLoginAktif<<" (Shift "
                    <<shiftLoginAktif<<", Petugas "
                    <<jenisPetugasAktif<<")\n";

                return true;
            }
        }

        return false;
    }

    void tampilDenah(){

        cout<<"\n";
        cout<<"+=====================================================+\n";
        cout<<"|                    DENAH PARKIR                      |\n";
        cout<<"+=====================================================+\n";

        for(int i=0;i<3;i++){

            int terisiLantai=0;

            for(int j=0;j<40;j++){
                if(parkir[i][j].terisi) terisiLantai++;
            }

            cout<<"\n  LANTAI "<<i+1
                <<"   [Terisi: "<<terisiLantai<<"/40"
                <<" | Kosong: "<<(40-terisiLantai)<<"/40]\n";
            cout<<"  ---------------------------------------------------\n";

            for(int j=0;j<40;j++){

                cout<<" [";

                if(j+1<10) cout<<"0";
                cout<<j+1;

                if(parkir[i][j].terisi)
                    cout<<"-X]";
                else
                    cout<<"-K]";

                if((j+1)%8==0)
                    cout<<"\n";
            }

            cout<<"\n";
        }

        cout<<"\n  Keterangan : [K] = Kosong    [X] = Terisi\n";
        cout<<"+=====================================================+\n";
    }

    // ==========================================
    // MENAMPILKAN DENAH LOKER PENITIPAN BARANG
    // ==========================================
    void tampilDenahPenitipan(){

        cout<<"\n";
        cout<<"+=====================================================+\n";
        cout<<"|              DENAH LOKER PENITIPAN                   |\n";
        cout<<"+=====================================================+\n";

        for(int i=0;i<3;i++){

            int terisiLoker=0;

            for(int j=0;j<20;j++){
                if(penitipan[i][j].terisi) terisiLoker++;
            }

            cout<<"\n  UKURAN "<<namaUkuranPenitipan(i)
                <<"   [Terisi: "<<terisiLoker<<"/20"
                <<" | Kosong: "<<(20-terisiLoker)<<"/20]\n";
            cout<<"  ---------------------------------------------------\n";

            for(int j=0;j<20;j++){

                cout<<" [";

                if(j+1<10) cout<<"0";
                cout<<j+1;

                if(penitipan[i][j].terisi)
                    cout<<"-X]";
                else
                    cout<<"-K]";

                if((j+1)%8==0)
                    cout<<"\n";
            }

            cout<<"\n";
        }

        cout<<"\n  Keterangan : [K] = Kosong    [X] = Terisi\n";
        cout<<"+=====================================================+\n";
    }

       void kendaraanMasuk(){

    string plat;
    string jenis;

    int lantai;
    int slot;

    cin.ignore(1000,'\n');

    cout<<"\n===== KENDARAAN MASUK =====\n";

    do{
        cout<<"Plat Nomor : ";
        getline(cin,plat);

        if(plat==""){
            cout<<"Plat nomor tidak boleh kosong!\n";
            continue;
        }

        bool platSudahAda=false;

        for(int i=0;i<3 && !platSudahAda;i++){
            for(int j=0;j<40;j++){
                if(parkir[i][j].terisi && parkir[i][j].plat==plat){
                    platSudahAda=true;
                    break;
                }
            }
        }

        if(platSudahAda){
            cout<<"Plat nomor ini sudah terdaftar dan sedang parkir! "
                <<"Silakan cek kembali atau gunakan plat yang berbeda.\n";
            continue;
        }

        break;

    }while(true);

    do{
        cout<<"Jenis Kendaraan (motor/mobil) : ";
        cin>>jenis;

        if(jenis!="motor" && jenis!="mobil"){
            cout<<"Jenis kendaraan tidak valid! Hanya menerima 'motor' atau 'mobil'.\n";
        }

    }while(jenis!="motor" && jenis!="mobil");

    tampilDenah();

    cout<<"Pilih Lantai (1-3) : ";
    cin>>lantai;

    cout<<"Pilih Slot (1-40) : ";
    cin>>slot;

    if(lantai<1 || lantai>3 || slot<1 || slot>40){

        cout<<"Slot tidak valid!\n";
        return;
    }

    lantai--;
    slot--;

    if(parkir[lantai][slot].terisi){

        cout<<"Slot sudah terisi!\n";
        return;
    }

    cout<<"Tanggal Masuk (tgl) : ";
    cin>>parkir[lantai][slot].tglMasuk;

    cout<<"Bulan Masuk (1-12) : ";
    cin>>parkir[lantai][slot].blnMasuk;

    cout<<"Tahun Masuk (mis. 2026) : ";
    cin>>parkir[lantai][slot].thnMasuk;

    cout<<"Jam Masuk : ";
    cin>>parkir[lantai][slot].jamMasuk;

    cout<<"Menit Masuk : ";
    cin>>parkir[lantai][slot].menitMasuk;

    parkir[lantai][slot].plat=plat;
    parkir[lantai][slot].jenis=jenis;
    parkir[lantai][slot].terisi=true;

    totalMasuk++;

    if(jenis=="motor")
        totalMotor++;
    else
        totalMobil++;

    cout<<"\nKendaraan berhasil masuk.\n";
    simpanParkir();
}


   void kendaraanKeluar(){

    string cari;

    cin.ignore(1000,'\n');

    cout<<"\nPlat Kendaraan : ";
    getline(cin,cari);

    bool ditemukan=false;

    for(int i=0;i<3;i++){

        for(int j=0;j<40;j++){

            if(parkir[i][j].terisi &&
               parkir[i][j].plat==cari){

                ditemukan=true;

                int tglKeluar,blnKeluar,thnKeluar;
                int jamKeluar,menitKeluar;
                string transaksi;
                string operatorParkir;
                string shift;

                cout<<"Tanggal Keluar (tgl) : ";
                cin>>tglKeluar;

                cout<<"Bulan Keluar (1-12) : ";
                cin>>blnKeluar;

                cout<<"Tahun Keluar (mis. 2026) : ";
                cin>>thnKeluar;

                cout<<"Jam Keluar : ";
                cin>>jamKeluar;

                cout<<"Menit Keluar : ";
                cin>>menitKeluar;

                cin.ignore(1000,'\n');

                do{
                    cout<<"Jenis Transaksi (cash/card) : ";
                    getline(cin,transaksi);

                    if(transaksi!="cash" && transaksi!="card"){
                        cout<<"Jenis transaksi tidak valid! Hanya menerima 'cash' atau 'card'.\n";
                    }

                }while(transaksi!="cash" && transaksi!="card");

                // Operator & Shift otomatis diambil dari akun
                // petugas yang sedang login, tidak diinput manual
                operatorParkir=petugasLoginAktif;
                shift=shiftLoginAktif;

                long hariMasukAbs=hitungTotalHari(
                    parkir[i][j].tglMasuk,
                    parkir[i][j].blnMasuk,
                    parkir[i][j].thnMasuk);

                long hariKeluarAbs=hitungTotalHari(
                    tglKeluar,blnKeluar,thnKeluar);

                long totalMenitMasuk=
                hariMasukAbs*1440+
                parkir[i][j].jamMasuk*60+
                parkir[i][j].menitMasuk;

                long totalMenitKeluar=
                hariKeluarAbs*1440+
                jamKeluar*60+
                menitKeluar;

                long selisih=totalMenitKeluar-totalMenitMasuk;

                // Jaga-jaga bila data tanggal/jam keluar salah input
                if(selisih<0)
                    selisih=0;

                int jam=selisih/60;
                int menit=selisih%60;

                int totalJam=jam;

                if(menit>0)
                    totalJam++;

                // ==========================================
                // DETEKSI OTOMATIS PARKIR INAP (24 JAM ATAU LEBIH)
                // ==========================================
                bool parkirInap=(totalJam>=24);
                int hariInap=0;
                int sisaJam=0;
                int biayaFlat=0;
                int biayaLebih=0;
                string keterangan="Parkir Biasa";

                int biaya;

                if(!parkirInap){

                    // ===== TARIF NORMAL PER JAM (<24 JAM) =====
                    if(parkir[i][j].jenis=="motor"){

                        if(totalJam<=1)
                            biaya=2000;
                        else
                            biaya=2000+((totalJam-1)*1000);
                    }
                    else{

                        if(totalJam<=1)
                            biaya=3000;
                        else
                            biaya=3000+((totalJam-1)*2000);
                    }
                }
                else{

                    // ===== PARKIR INAP (>=24 JAM) =====
                    // Setiap kelipatan 24 jam penuh dikenakan tarif
                    // flat harian. Sisa jam (kurang dari 24 jam)
                    // dihitung terpisah memakai tarif normal per jam
                    // (mulai dari tarif jam pertama lagi), lalu
                    // dijumlahkan ke biaya flat harian.
                    hariInap=totalJam/24;
                    sisaJam=totalJam%24;

                    int flatRate=(parkir[i][j].jenis=="motor")?15000:25000;
                    biayaFlat=hariInap*flatRate;

                    if(sisaJam>0){

                        if(parkir[i][j].jenis=="motor"){

                            if(sisaJam<=1)
                                biayaLebih=2000;
                            else
                                biayaLebih=2000+((sisaJam-1)*1000);
                        }
                        else{

                            if(sisaJam<=1)
                                biayaLebih=3000;
                            else
                                biayaLebih=3000+((sisaJam-1)*2000);
                        }
                    }

                    biaya=biayaFlat+biayaLebih;

                    keterangan="Parkir Inap";

                    cout<<"\n*** Kendaraan ini terdeteksi PARKIR INAP ("
                        <<hariInap<<" hari";
                    if(sisaJam>0)
                        cout<<" + "<<sisaJam<<" jam";
                    cout<<") ***\n";
                    cout<<"*** Biaya flat harian : "<<hariInap<<" x Rp "
                        <<((parkir[i][j].jenis=="motor")?15000:25000)
                        <<" = Rp "<<biayaFlat<<" ***\n";
                    if(sisaJam>0)
                        cout<<"*** Biaya sisa jam ("<<sisaJam
                            <<" jam) : Rp "<<biayaLebih<<" ***\n";
                    cout<<"*** Total biaya : Rp "<<biaya<<" ***\n";
                }

                // ==========================================
                // FITUR MEMBER: CEK & TERAPKAN DISKON
                // ==========================================
                bool isMember=false;
                string kodeMemberDipakai="";
                int idxMember=-1;
                int biayaSebelumDiskon=biaya;

                string punyaMember;

                cout<<"\nApakah pelanggan member? (ya/tidak) : ";
                cin>>punyaMember;

                if(punyaMember=="ya"){

                    string noHPMember;

                    cout<<"Masukkan No. HP Member : ";
                    cin>>noHPMember;

                    idxMember=cariMemberByHP(noHPMember);

                    if(idxMember!=-1){

                        isMember=true;
                        kodeMemberDipakai=listMember[idxMember].kodeMember;

                        int potongan=biaya*DISKON_MEMBER_PERSEN/100;
                        biaya=biaya-potongan;

                        totalDiskonDiberikan+=potongan;

                        cout<<"\n*** Member "<<kodeMemberDipakai
                            <<" terverifikasi! Diskon "
                            <<DISKON_MEMBER_PERSEN<<"% = Rp "
                            <<potongan<<" ***\n";
                        cout<<"*** Biaya setelah diskon : Rp "
                            <<biaya<<" ***\n";
                    }
                    else{
                        cout<<"\nNomor HP tidak terdaftar sebagai member.\n";
                        cout<<"Transaksi dilanjutkan tanpa diskon.\n";
                    }
                }

                cout<<"\nTotal biaya yang harus dibayar : Rp "<<biaya<<endl;

                string konfirmasi;

                do{
                    cout<<"Konfirmasi Pembayaran (ya/tidak) : ";
                    cin>>konfirmasi;

                    if(konfirmasi!="ya" && konfirmasi!="tidak"){
                        cout<<"Input tidak valid! Ketik 'ya' atau 'tidak'.\n";
                    }
                    else if(konfirmasi=="tidak"){
                        cout<<"Pembayaran belum dikonfirmasi, silakan konfirmasi ulang.\n";
                    }

                }while(konfirmasi!="ya");

                cout<<"\nPembayaran dikonfirmasi. Transaksi berhasil.\n";

                totalPendapatan+=biaya;

                dataRiwayat[jumlahRiwayat].plat=
                parkir[i][j].plat;

                dataRiwayat[jumlahRiwayat].jenis=
                parkir[i][j].jenis;

                dataRiwayat[jumlahRiwayat].keterangan=
                keterangan;

                dataRiwayat[jumlahRiwayat].biaya=
                biaya;

                jumlahRiwayat++;

                // ===========================
                // BUAT & CETAK STRUK (class Struk)
                // ===========================

                Struk struk;

                struk.transaksi=transaksi;
                struk.jenis=parkir[i][j].jenis;
                struk.plat=parkir[i][j].plat;
                struk.tglMasuk=parkir[i][j].tglMasuk;
                struk.blnMasuk=parkir[i][j].blnMasuk;
                struk.thnMasuk=parkir[i][j].thnMasuk;
                struk.jamMasuk=parkir[i][j].jamMasuk;
                struk.menitMasuk=parkir[i][j].menitMasuk;
                struk.tglKeluar=tglKeluar;
                struk.blnKeluar=blnKeluar;
                struk.thnKeluar=thnKeluar;
                struk.jamKeluar=jamKeluar;
                struk.menitKeluar=menitKeluar;
                struk.jam=jam;
                struk.menit=menit;
                struk.biaya=biaya;
                struk.operatorParkir=operatorParkir;
                struk.shift=shift;
                struk.keterangan=keterangan;
                struk.ada=true;
                struk.inap=parkirInap;
                struk.hariInap=hariInap;
                struk.sisaJam=sisaJam;
                struk.tarifInapPerHari=(parkir[i][j].jenis=="motor")?15000:25000;
                struk.biayaFlat=biayaFlat;
                struk.biayaLebih=biayaLebih;
                struk.isMember=isMember;
                struk.kodeMember=kodeMemberDipakai;
                struk.biayaSebelumDiskon=biayaSebelumDiskon;
                struk.diskonPersen=isMember?DISKON_MEMBER_PERSEN:0;

                struk.cetak();

                strukTerakhir=struk;

                if(isMember){
                    tambahPoinMember(idxMember,biaya);
                }

                // kendaraan keluar
                parkir[i][j]=SlotParkir();
                simpanParkir();
                simpanLaporan();

                return;
            }
        }
    }

    if(!ditemukan)
        cout<<"Kendaraan tidak ditemukan.\n";
}


void cariKendaraan(){

    cin.ignore(1000,'\n');

    string cari;

    cout<<"\nMasukkan Plat Nomor : ";
    getline(cin,cari);

    ifstream file("parkir.txt");

    if(!file){

        cout<<"Data parkir tidak tersedia.\n";
        return;
    }

    string baris;
    bool ditemukan=false;

    while(getline(file,baris)){

        if(baris.find("Plat")!=string::npos){

            string plat=baris.substr(baris.find(":")+2);

            string jenis;
            string lantai;
            string slot;
            string tanggal;
            string jam;

            getline(file,jenis);
            getline(file,lantai);
            getline(file,slot);
            getline(file,tanggal);
            getline(file,jam);

            if(plat==cari){

                cout<<"\n===== DATA KENDARAAN =====\n";
                cout<<baris<<endl;
                cout<<jenis<<endl;
                cout<<lantai<<endl;
                cout<<slot<<endl;
                cout<<tanggal<<endl;
                cout<<jam<<endl;

                ditemukan=true;
                break;
            }
        }
    }

    file.close();

    if(!ditemukan)
        cout<<"Kendaraan tidak ditemukan.\n";
}

// ==========================================
// PETUGAS: BARANG MASUK (PENITIPAN)
// ==========================================
void barangMasuk(){

    string namaPenitip;
    string noHP;
    string namaBarang;
    string ukuranPilih;

    int idxUkuran;
    int slot;

    cin.ignore(1000,'\n');

    cout<<"\n===== BARANG MASUK (PENITIPAN) =====\n";

    cout<<"Nama Penitip : ";
    getline(cin,namaPenitip);

    if(namaPenitip==""){
        cout<<"Nama penitip tidak boleh kosong! Transaksi dibatalkan.\n";
        return;
    }

    cout<<"No. HP       : ";
    getline(cin,noHP);

    while(!noHPValid(noHP)){

        cout<<"No. HP tidak valid! Harus berupa angka saja\n";
        cout<<"dengan panjang 9-15 digit (contoh: 081234567890).\n";
        cout<<"No. HP       : ";
        getline(cin,noHP);
    }

    cout<<"Nama Barang  : ";
    getline(cin,namaBarang);

    if(namaBarang==""){
        cout<<"Nama barang tidak boleh kosong! Transaksi dibatalkan.\n";
        return;
    }

    do{
        cout<<"Ukuran Loker (kecil/sedang/besar) : ";
        cin>>ukuranPilih;

        idxUkuran=indexUkuranPenitipan(ukuranPilih);

        if(idxUkuran==-1){
            cout<<"Ukuran tidak valid! Hanya menerima 'kecil', 'sedang', atau 'besar'.\n";
        }

    }while(idxUkuran==-1);

    tampilDenahPenitipan();

    cout<<"Pilih Slot Loker (1-20) : ";
    cin>>slot;

    if(slot<1 || slot>20){

        cout<<"Slot tidak valid!\n";
        return;
    }

    slot--;

    if(penitipan[idxUkuran][slot].terisi){

        cout<<"Slot sudah terisi!\n";
        return;
    }

    cout<<"Tanggal Masuk (tgl) : ";
    cin>>penitipan[idxUkuran][slot].tglMasuk;

    cout<<"Bulan Masuk (1-12) : ";
    cin>>penitipan[idxUkuran][slot].blnMasuk;

    cout<<"Tahun Masuk (mis. 2026) : ";
    cin>>penitipan[idxUkuran][slot].thnMasuk;

    cout<<"Jam Masuk : ";
    cin>>penitipan[idxUkuran][slot].jamMasuk;

    cout<<"Menit Masuk : ";
    cin>>penitipan[idxUkuran][slot].menitMasuk;

    totalBarangMasuk++;

    string kodeTiket="TTP-"+angkaKeString(totalBarangMasuk);

    penitipan[idxUkuran][slot].kodeTiket=kodeTiket;
    penitipan[idxUkuran][slot].namaPenitip=namaPenitip;
    penitipan[idxUkuran][slot].noHP=noHP;
    penitipan[idxUkuran][slot].namaBarang=namaBarang;
    penitipan[idxUkuran][slot].ukuran=namaUkuranPenitipan(idxUkuran);
    penitipan[idxUkuran][slot].terisi=true;

    if(idxUkuran==0)
        totalKecil++;
    else if(idxUkuran==1)
        totalSedang++;
    else
        totalBesar++;

    cout<<"\nBarang berhasil dititipkan.\n";
    cout<<"Kode Tiket Anda : "<<kodeTiket<<"\n";
    cout<<"Harap simpan kode tiket ini untuk pengambilan barang.\n";

    simpanPenitipan();
}

// ==========================================
// PETUGAS: BARANG KELUAR (PENGAMBILAN PENITIPAN)
// ==========================================
void barangKeluar(){

    string kodeTiketCari;

    cin.ignore(1000,'\n');

    cout<<"\nMasukkan Kode Tiket : ";
    getline(cin,kodeTiketCari);

    bool ditemukan=false;

    for(int i=0;i<3;i++){

        for(int j=0;j<20;j++){

            if(penitipan[i][j].terisi &&
               penitipan[i][j].kodeTiket==kodeTiketCari){

                ditemukan=true;

                int tglKeluar,blnKeluar,thnKeluar;
                int jamKeluar,menitKeluar;
                string transaksi;
                string operatorPenitipan;
                string shift;

                cout<<"Tanggal Keluar (tgl) : ";
                cin>>tglKeluar;

                cout<<"Bulan Keluar (1-12) : ";
                cin>>blnKeluar;

                cout<<"Tahun Keluar (mis. 2026) : ";
                cin>>thnKeluar;

                cout<<"Jam Keluar : ";
                cin>>jamKeluar;

                cout<<"Menit Keluar : ";
                cin>>menitKeluar;

                cin.ignore(1000,'\n');

                do{
                    cout<<"Jenis Transaksi (cash/card) : ";
                    getline(cin,transaksi);

                    if(transaksi!="cash" && transaksi!="card"){
                        cout<<"Jenis transaksi tidak valid! Hanya menerima 'cash' atau 'card'.\n";
                    }

                }while(transaksi!="cash" && transaksi!="card");

                // Operator & Shift otomatis diambil dari akun
                // petugas yang sedang login, tidak diinput manual
                operatorPenitipan=petugasLoginAktif;
                shift=shiftLoginAktif;

                long hariMasukAbs=hitungTotalHari(
                    penitipan[i][j].tglMasuk,
                    penitipan[i][j].blnMasuk,
                    penitipan[i][j].thnMasuk);

                long hariKeluarAbs=hitungTotalHari(
                    tglKeluar,blnKeluar,thnKeluar);

                long totalMenitMasuk=
                hariMasukAbs*1440+
                penitipan[i][j].jamMasuk*60+
                penitipan[i][j].menitMasuk;

                long totalMenitKeluar=
                hariKeluarAbs*1440+
                jamKeluar*60+
                menitKeluar;

                long selisih=totalMenitKeluar-totalMenitMasuk;

                // Jaga-jaga bila data tanggal/jam keluar salah input
                if(selisih<0)
                    selisih=0;

                int jam=selisih/60;
                int menit=selisih%60;

                int totalJam=jam;

                if(menit>0)
                    totalJam++;

                // ==========================================
                // DETEKSI OTOMATIS PENITIPAN LAMA (24 JAM ATAU LEBIH)
                // ==========================================
                bool penitipanLama=(totalJam>=24);
                int hariLama=0;
                int sisaJam=0;
                int biayaFlat=0;
                int biayaLebih=0;
                string keterangan="Penitipan Biasa";

                int biaya;

                if(!penitipanLama){

                    // ===== TARIF NORMAL PER JAM (<24 JAM) =====
                    if(totalJam<=1)
                        biaya=tarifPertamaPenitipan(i);
                    else
                        biaya=tarifPertamaPenitipan(i)+
                              ((totalJam-1)*tarifBerikutnyaPenitipan(i));
                }
                else{

                    // ===== PENITIPAN LAMA (>=24 JAM) =====
                    // Setiap kelipatan 24 jam penuh dikenakan tarif
                    // flat harian. Sisa jam (kurang dari 24 jam)
                    // dihitung terpisah memakai tarif normal per jam
                    // (mulai dari tarif jam pertama lagi), lalu
                    // dijumlahkan ke biaya flat harian.
                    hariLama=totalJam/24;
                    sisaJam=totalJam%24;

                    int flatRate=tarifFlatHarianPenitipan(i);
                    biayaFlat=hariLama*flatRate;

                    if(sisaJam>0){

                        if(sisaJam<=1)
                            biayaLebih=tarifPertamaPenitipan(i);
                        else
                            biayaLebih=tarifPertamaPenitipan(i)+
                                       ((sisaJam-1)*tarifBerikutnyaPenitipan(i));
                    }

                    biaya=biayaFlat+biayaLebih;

                    keterangan="Penitipan Lama";

                    cout<<"\n*** Barang ini terdeteksi PENITIPAN LAMA ("
                        <<hariLama<<" hari";
                    if(sisaJam>0)
                        cout<<" + "<<sisaJam<<" jam";
                    cout<<") ***\n";
                    cout<<"*** Biaya flat harian : "<<hariLama<<" x Rp "
                        <<flatRate
                        <<" = Rp "<<biayaFlat<<" ***\n";
                    if(sisaJam>0)
                        cout<<"*** Biaya sisa jam ("<<sisaJam
                            <<" jam) : Rp "<<biayaLebih<<" ***\n";
                    cout<<"*** Total biaya : Rp "<<biaya<<" ***\n";
                }

                // ==========================================
                // FITUR MEMBER: CEK & TERAPKAN DISKON
                // ==========================================
                bool isMember=false;
                string kodeMemberDipakai="";
                int idxMember=-1;
                int biayaSebelumDiskon=biaya;

                string punyaMember;

                cout<<"\nApakah pelanggan member? (ya/tidak) : ";
                cin>>punyaMember;

                if(punyaMember=="ya"){

                    string noHPMember;

                    cout<<"Masukkan No. HP Member : ";
                    cin>>noHPMember;

                    idxMember=cariMemberByHP(noHPMember);

                    if(idxMember!=-1){

                        isMember=true;
                        kodeMemberDipakai=listMember[idxMember].kodeMember;

                        int potongan=biaya*DISKON_MEMBER_PERSEN/100;
                        biaya=biaya-potongan;

                        totalDiskonDiberikan+=potongan;

                        cout<<"\n*** Member "<<kodeMemberDipakai
                            <<" terverifikasi! Diskon "
                            <<DISKON_MEMBER_PERSEN<<"% = Rp "
                            <<potongan<<" ***\n";
                        cout<<"*** Biaya setelah diskon : Rp "
                            <<biaya<<" ***\n";
                    }
                    else{
                        cout<<"\nNomor HP tidak terdaftar sebagai member.\n";
                        cout<<"Transaksi dilanjutkan tanpa diskon.\n";
                    }
                }

                cout<<"\nTotal biaya yang harus dibayar : Rp "<<biaya<<endl;

                string konfirmasi;

                do{
                    cout<<"Konfirmasi Pembayaran (ya/tidak) : ";
                    cin>>konfirmasi;

                    if(konfirmasi!="ya" && konfirmasi!="tidak"){
                        cout<<"Input tidak valid! Ketik 'ya' atau 'tidak'.\n";
                    }
                    else if(konfirmasi=="tidak"){
                        cout<<"Pembayaran belum dikonfirmasi, silakan konfirmasi ulang.\n";
                    }

                }while(konfirmasi!="ya");

                cout<<"\nPembayaran dikonfirmasi. Barang berhasil diambil.\n";

                totalPendapatanPenitipan+=biaya;

                dataRiwayatPenitipan[jumlahRiwayatPenitipan].kodeTiket=
                penitipan[i][j].kodeTiket;

                dataRiwayatPenitipan[jumlahRiwayatPenitipan].namaPenitip=
                penitipan[i][j].namaPenitip;

                dataRiwayatPenitipan[jumlahRiwayatPenitipan].namaBarang=
                penitipan[i][j].namaBarang;

                dataRiwayatPenitipan[jumlahRiwayatPenitipan].ukuran=
                penitipan[i][j].ukuran;

                dataRiwayatPenitipan[jumlahRiwayatPenitipan].keterangan=
                keterangan;

                dataRiwayatPenitipan[jumlahRiwayatPenitipan].biaya=
                biaya;

                jumlahRiwayatPenitipan++;

                // ===========================
                // BUAT & CETAK STRUK PENITIPAN
                // ===========================

                StrukPenitipan struk;

                struk.kodeTiket=penitipan[i][j].kodeTiket;
                struk.namaPenitip=penitipan[i][j].namaPenitip;
                struk.noHP=penitipan[i][j].noHP;
                struk.namaBarang=penitipan[i][j].namaBarang;
                struk.ukuran=penitipan[i][j].ukuran;
                struk.tglMasuk=penitipan[i][j].tglMasuk;
                struk.blnMasuk=penitipan[i][j].blnMasuk;
                struk.thnMasuk=penitipan[i][j].thnMasuk;
                struk.jamMasuk=penitipan[i][j].jamMasuk;
                struk.menitMasuk=penitipan[i][j].menitMasuk;
                struk.tglKeluar=tglKeluar;
                struk.blnKeluar=blnKeluar;
                struk.thnKeluar=thnKeluar;
                struk.jamKeluar=jamKeluar;
                struk.menitKeluar=menitKeluar;
                struk.jam=jam;
                struk.menit=menit;
                struk.biaya=biaya;
                struk.operatorPenitipan=operatorPenitipan;
                struk.shift=shift;
                struk.keterangan=keterangan;
                struk.ada=true;
                struk.lama=penitipanLama;
                struk.hariLama=hariLama;
                struk.sisaJam=sisaJam;
                struk.tarifFlatPerHari=tarifFlatHarianPenitipan(i);
                struk.biayaFlat=biayaFlat;
                struk.biayaLebih=biayaLebih;
                struk.isMember=isMember;
                struk.kodeMember=kodeMemberDipakai;
                struk.biayaSebelumDiskon=biayaSebelumDiskon;
                struk.diskonPersen=isMember?DISKON_MEMBER_PERSEN:0;

                struk.cetak();

                strukPenitipanTerakhir=struk;

                if(isMember){
                    tambahPoinMember(idxMember,biaya);
                }

                // barang sudah diambil, kosongkan loker
                penitipan[i][j]=SlotPenitipan();
                simpanPenitipan();
                simpanLaporan();

                return;
            }
        }
    }

    if(!ditemukan)
        cout<<"Kode tiket tidak ditemukan. Periksa kembali kode tiket Anda.\n";
}

// ==========================================
// PETUGAS/PELANGGAN: CARI DATA BARANG PENITIPAN
// ==========================================
void cariBarang(){

    cin.ignore(1000,'\n');

    string cari;

    cout<<"\nMasukkan Kode Tiket : ";
    getline(cin,cari);

    ifstream file("penitipan.txt");

    if(!file){

        cout<<"Data penitipan tidak tersedia.\n";
        return;
    }

    string baris;
    bool ditemukan=false;

    while(getline(file,baris)){

        if(baris.find("Kode Tiket")!=string::npos){

            string kode=baris.substr(baris.find(":")+2);

            string penitip;
            string barang;
            string ukuran;
            string tanggal;
            string jam;

            getline(file,penitip);
            getline(file,barang);
            getline(file,ukuran);
            getline(file,tanggal);
            getline(file,jam);

            if(kode==cari){

                cout<<"\n===== DATA BARANG PENITIPAN =====\n";
                cout<<baris<<endl;
                cout<<penitip<<endl;
                cout<<barang<<endl;
                cout<<ukuran<<endl;
                cout<<tanggal<<endl;
                cout<<jam<<endl;

                ditemukan=true;
                break;
            }
        }
    }

    file.close();

    if(!ditemukan)
        cout<<"Kode tiket tidak ditemukan.\n";
}

// ==========================================
// PETUGAS: PERPANJANG MASA PENITIPAN BARANG
// ==========================================
// Fitur ini memungkinkan penitip membayar biaya
// yang sudah berjalan sampai saat ini TANPA
// mengambil barangnya, sehingga hitungan waktu
// sewa loker dimulai ulang dari titik tersebut.
// Barang tetap berada di loker yang sama.
// ==========================================
void perpanjangPenitipan(){

    string kodeTiketCari;

    cin.ignore(1000,'\n');

    cout<<"\n===== PERPANJANG PENITIPAN BARANG =====\n";
    cout<<"Masukkan Kode Tiket : ";
    getline(cin,kodeTiketCari);

    bool ditemukan=false;

    for(int i=0;i<3;i++){

        for(int j=0;j<20;j++){

            if(penitipan[i][j].terisi &&
               penitipan[i][j].kodeTiket==kodeTiketCari){

                ditemukan=true;

                cout<<"\nData ditemukan.\n";
                cout<<"Penitip : "<<penitipan[i][j].namaPenitip<<endl;
                cout<<"Barang  : "<<penitipan[i][j].namaBarang<<endl;
                cout<<"Ukuran  : "<<penitipan[i][j].ukuran<<endl;

                int tglCatat,blnCatat,thnCatat;
                int jamCatat,menitCatat;

                cout<<"\nMasukkan Tanggal/Jam Perpanjangan (waktu sekarang):\n";

                cout<<"Tanggal (tgl) : ";
                cin>>tglCatat;

                cout<<"Bulan (1-12) : ";
                cin>>blnCatat;

                cout<<"Tahun (mis. 2026) : ";
                cin>>thnCatat;

                cout<<"Jam : ";
                cin>>jamCatat;

                cout<<"Menit : ";
                cin>>menitCatat;

                long hariMasukAbs=hitungTotalHari(
                    penitipan[i][j].tglMasuk,
                    penitipan[i][j].blnMasuk,
                    penitipan[i][j].thnMasuk);

                long hariCatatAbs=hitungTotalHari(
                    tglCatat,blnCatat,thnCatat);

                long totalMenitMasuk=
                hariMasukAbs*1440+
                penitipan[i][j].jamMasuk*60+
                penitipan[i][j].menitMasuk;

                long totalMenitCatat=
                hariCatatAbs*1440+
                jamCatat*60+
                menitCatat;

                long selisih=totalMenitCatat-totalMenitMasuk;

                if(selisih<0)
                    selisih=0;

                int jam=selisih/60;
                int menit=selisih%60;

                int totalJam=jam;

                if(menit>0)
                    totalJam++;

                bool penitipanLama=(totalJam>=24);
                int hariLama=0;
                int sisaJam=0;
                int biayaFlat=0;
                int biayaLebih=0;
                int biaya;

                if(!penitipanLama){

                    if(totalJam<=1)
                        biaya=tarifPertamaPenitipan(i);
                    else
                        biaya=tarifPertamaPenitipan(i)+
                              ((totalJam-1)*tarifBerikutnyaPenitipan(i));
                }
                else{

                    hariLama=totalJam/24;
                    sisaJam=totalJam%24;

                    int flatRate=tarifFlatHarianPenitipan(i);
                    biayaFlat=hariLama*flatRate;

                    if(sisaJam>0){

                        if(sisaJam<=1)
                            biayaLebih=tarifPertamaPenitipan(i);
                        else
                            biayaLebih=tarifPertamaPenitipan(i)+
                                       ((sisaJam-1)*tarifBerikutnyaPenitipan(i));
                    }

                    biaya=biayaFlat+biayaLebih;
                }

                cout<<"\nBiaya yang berjalan sampai saat ini : Rp "
                    <<biaya<<endl;

                string konfirmasi;

                do{
                    cout<<"Konfirmasi Pembayaran Perpanjangan (ya/tidak) : ";
                    cin>>konfirmasi;

                    if(konfirmasi!="ya" && konfirmasi!="tidak"){
                        cout<<"Input tidak valid! Ketik 'ya' atau 'tidak'.\n";
                    }
                    else if(konfirmasi=="tidak"){
                        cout<<"Perpanjangan dibatalkan.\n";
                        return;
                    }

                }while(konfirmasi!="ya");

                totalPendapatanPenitipan+=biaya;

                dataRiwayatPenitipan[jumlahRiwayatPenitipan].kodeTiket=
                penitipan[i][j].kodeTiket;

                dataRiwayatPenitipan[jumlahRiwayatPenitipan].namaPenitip=
                penitipan[i][j].namaPenitip;

                dataRiwayatPenitipan[jumlahRiwayatPenitipan].namaBarang=
                penitipan[i][j].namaBarang;

                dataRiwayatPenitipan[jumlahRiwayatPenitipan].ukuran=
                penitipan[i][j].ukuran;

                dataRiwayatPenitipan[jumlahRiwayatPenitipan].keterangan=
                "Perpanjangan Penitipan";

                dataRiwayatPenitipan[jumlahRiwayatPenitipan].biaya=
                biaya;

                jumlahRiwayatPenitipan++;

                // Hitungan waktu sewa dimulai ulang dari titik
                // pembayaran perpanjangan ini. Barang tetap
                // berada di loker yang sama.
                penitipan[i][j].tglMasuk=tglCatat;
                penitipan[i][j].blnMasuk=blnCatat;
                penitipan[i][j].thnMasuk=thnCatat;
                penitipan[i][j].jamMasuk=jamCatat;
                penitipan[i][j].menitMasuk=menitCatat;

                cout<<"\nPerpanjangan berhasil. Barang tetap berada di\n";
                cout<<"loker yang sama dan hitungan waktu dimulai ulang.\n";

                simpanPenitipan();
                simpanLaporan();

                return;
            }
        }
    }

    if(!ditemukan)
        cout<<"Kode tiket tidak ditemukan.\n";
}

// ==========================================
// PETUGAS/PELANGGAN: CARI BARANG BERDASARKAN NAMA PENITIP
// ==========================================
// Berbeda dengan cariBarang() yang mencari berdasarkan
// kode tiket, fungsi ini mencari berdasarkan nama penitip
// dan bisa menampilkan lebih dari satu hasil, karena satu
// orang mungkin menitipkan lebih dari satu barang.
// ==========================================
void cariBarangByNama(){

    cin.ignore(1000,'\n');

    string cariNama;

    cout<<"\nMasukkan Nama Penitip : ";
    getline(cin,cariNama);

    ifstream file("penitipan.txt");

    if(!file){

        cout<<"Data penitipan tidak tersedia.\n";
        return;
    }

    string baris;
    bool ditemukan=false;

    string kode="",penitip="",barang="",ukuran="",tanggal="",jam="";
    int tahapBaris=0;

    while(getline(file,baris)){

        if(baris.find("Kode Tiket")!=string::npos){
            kode=baris;
            tahapBaris=1;
            continue;
        }

        if(tahapBaris==1){ penitip=baris; tahapBaris=2; continue; }
        if(tahapBaris==2){ barang=baris; tahapBaris=3; continue; }
        if(tahapBaris==3){ ukuran=baris; tahapBaris=4; continue; }
        if(tahapBaris==4){ tanggal=baris; tahapBaris=5; continue; }
        if(tahapBaris==5){

            jam=baris;
            tahapBaris=0;

            if(penitip.find(cariNama)!=string::npos && cariNama!=""){

                if(!ditemukan)
                    cout<<"\n===== HASIL PENCARIAN BARANG =====\n";

                cout<<"\n"<<kode<<endl;
                cout<<penitip<<endl;
                cout<<barang<<endl;
                cout<<ukuran<<endl;
                cout<<tanggal<<endl;
                cout<<jam<<endl;
                cout<<"--------------------------\n";

                ditemukan=true;
            }
        }
    }

    file.close();

    if(!ditemukan)
        cout<<"Tidak ditemukan barang atas nama tersebut.\n";
}

// ==========================================
// MENU KHUSUS PETUGAS PARKIR
// Hanya berisi menu-menu yang berkaitan dengan
// parkir kendaraan. Petugas dengan jenis
// "Penitipan" tidak bisa mengakses menu ini.
// ==========================================
void menuPetugasParkir(){

    int pilih;

    do{

        cout<<"\n========== MENU PETUGAS PARKIR ==========\n";
        cout<<"1. Kendaraan Masuk\n";
        cout<<"2. Kendaraan Keluar\n";
        cout<<"3. Cari Kendaraan\n";
        cout<<"4. Lihat Denah Parkir\n";
        cout<<"5. Daftarkan Pelanggan Sebagai Member\n";
        cout<<"6. Lihat Daftar Member\n";
        cout<<"7. Logout\n";
        cout<<"Pilih : ";
        cin>>pilih;

        switch(pilih){

        case 1:
            kendaraanMasuk();
            break;

        case 2:
            kendaraanKeluar();
            break;

        case 3:
            cariKendaraan();
            break;

        case 4:
            tampilDenah();
            break;

        case 5:
            daftarMember();
            break;

        case 6:
            tampilMember();
            break;

        case 7:
            cout<<"\nLogout berhasil.\n";
            break;

        default:
            cout<<"\nMenu tidak tersedia.\n";
        }

    }while(pilih!=7);
}

// ==========================================
// MENU KHUSUS PETUGAS BARANG (PENITIPAN)
// Hanya berisi menu-menu yang berkaitan dengan
// penitipan barang. Petugas dengan jenis
// "Parkir" tidak bisa mengakses menu ini.
// ==========================================
void menuPetugasPenitipan(){

    int pilih;

    do{

        cout<<"\n========== MENU PETUGAS BARANG (PENITIPAN) ==========\n";
        cout<<"1. Barang Masuk\n";
        cout<<"2. Barang Keluar\n";
        cout<<"3. Cari Barang (Kode Tiket)\n";
        cout<<"4. Cari Barang (Nama Penitip)\n";
        cout<<"5. Lihat Denah Loker Penitipan\n";
        cout<<"6. Perpanjang Penitipan\n";
        cout<<"7. Daftarkan Pelanggan Sebagai Member\n";
        cout<<"8. Lihat Daftar Member\n";
        cout<<"9. Logout\n";
        cout<<"Pilih : ";
        cin>>pilih;

        switch(pilih){

        case 1:
            barangMasuk();
            break;

        case 2:
            barangKeluar();
            break;

        case 3:
            cariBarang();
            break;

        case 4:
            cariBarangByNama();
            break;

        case 5:
            tampilDenahPenitipan();
            break;

        case 6:
            perpanjangPenitipan();
            break;

        case 7:
            daftarMember();
            break;

        case 8:
            tampilMember();
            break;

        case 9:
            cout<<"\nLogout berhasil.\n";
            break;

        default:
            cout<<"\nMenu tidak tersedia.\n";
        }

    }while(pilih!=9);
}

// ==========================================
// DISPATCHER MENU PETUGAS
// Menentukan submenu mana yang ditampilkan
// berdasarkan jenis petugas yang sedang login
// (jenisPetugasAktif), sehingga petugas parkir
// dan petugas barang benar-benar terpisah dan
// tidak bisa saling mengakses menu satu sama lain.
// ==========================================
void menuPetugas(){

    if(jenisPetugasAktif=="Parkir"){

        menuPetugasParkir();
    }
    else if(jenisPetugasAktif=="Penitipan"){

        menuPetugasPenitipan();
    }
    else{

        cout<<"\nJenis petugas tidak dikenali. Hubungi admin\n";
        cout<<"untuk memperbaiki data jenis petugas Anda.\n";
    }
}
void simpanParkir(){

    ofstream file("parkir.txt");

    for(int i=0;i<3;i++){

        for(int j=0;j<40;j++){

            if(parkir[i][j].terisi){

                file<<"Plat    : "<<parkir[i][j].plat<<endl;
                file<<"Jenis   : "<<parkir[i][j].jenis<<endl;
                file<<"Lantai  : "<<i+1<<endl;
                file<<"Slot    : "<<j+1<<endl;

                file<<"Tanggal Masuk : "
                    <<parkir[i][j].tglMasuk<<"/"
                    <<parkir[i][j].blnMasuk<<"/"
                    <<parkir[i][j].thnMasuk<<endl;

                file<<"Jam Masuk : ";

                if(parkir[i][j].jamMasuk<10)
                    file<<"0";

                file<<parkir[i][j].jamMasuk<<":";

                if(parkir[i][j].menitMasuk<10)
                    file<<"0";

                file<<parkir[i][j].menitMasuk<<endl;

                file<<"--------------------------"<<endl;
            }
        }
    }

    file.close();
}

// ==========================================
// MENYIMPAN DATA LOKER PENITIPAN YANG SEDANG TERISI
// ==========================================
void simpanPenitipan(){

    ofstream file("penitipan.txt");

    for(int i=0;i<3;i++){

        for(int j=0;j<20;j++){

            if(penitipan[i][j].terisi){

                file<<"Kode Tiket : "<<penitipan[i][j].kodeTiket<<endl;
                file<<"Nama Penitip : "<<penitipan[i][j].namaPenitip<<endl;
                file<<"Nama Barang : "<<penitipan[i][j].namaBarang<<endl;
                file<<"Ukuran Loker : "<<penitipan[i][j].ukuran<<endl;

                file<<"Tanggal Masuk : "
                    <<penitipan[i][j].tglMasuk<<"/"
                    <<penitipan[i][j].blnMasuk<<"/"
                    <<penitipan[i][j].thnMasuk<<endl;

                file<<"Jam Masuk : ";

                if(penitipan[i][j].jamMasuk<10)
                    file<<"0";

                file<<penitipan[i][j].jamMasuk<<":";

                if(penitipan[i][j].menitMasuk<10)
                    file<<"0";

                file<<penitipan[i][j].menitMasuk<<endl;

                file<<"--------------------------"<<endl;
            }
        }
    }

    file.close();
}

void simpanLaporan(){

    ofstream laporan("laporan.txt");

    laporan<<"===== LAPORAN PARKIR =====\n";

    laporan<<"Total Kendaraan Masuk : "
           <<totalMasuk<<endl;

    laporan<<"Total Motor : "
           <<totalMotor<<endl;

    laporan<<"Total Mobil : "
           <<totalMobil<<endl;

    laporan<<"Total Pendapatan : Rp "
           <<totalPendapatan<<endl;

    laporan<<"\n===== KENDARAAN SEDANG PARKIR =====\n";

    bool kosong=true;

    for(int i=0;i<3;i++){

        for(int j=0;j<40;j++){

            if(parkir[i][j].terisi){

                kosong=false;

                laporan<<"Plat    : "
                       <<parkir[i][j].plat<<endl;

                laporan<<"Jenis   : "
                       <<parkir[i][j].jenis<<endl;

                laporan<<"Lantai  : "
                       <<i+1<<endl;

                laporan<<"Slot    : "
                       <<j+1<<endl;

                laporan<<"--------------------------\n";
            }
        }
    }

    if(kosong)
        laporan<<"Tidak ada kendaraan yang sedang parkir.\n";

    laporan<<"\n===== RIWAYAT (Keterangan: Parkir Biasa / Parkir Inap) =====\n";

    laporan<<"---------------------------------------------------------\n";
    laporan<<"No\tPlat\tJenis\tKeterangan\tBiaya\n";
    laporan<<"---------------------------------------------------------\n";

    for(int i=0;i<jumlahRiwayat;i++){

        laporan<<i+1<<"\t"
               <<dataRiwayat[i].plat<<"\t"
               <<dataRiwayat[i].jenis<<"\t"
               <<dataRiwayat[i].keterangan<<"\tRp "
               <<dataRiwayat[i].biaya<<endl;
    }

    laporan<<"---------------------------------------------------------\n";

    laporan<<"\n\n===== LAPORAN PENITIPAN BARANG =====\n";

    laporan<<"Total Barang Dititipkan : "
           <<totalBarangMasuk<<endl;

    laporan<<"Total Loker Kecil  : "
           <<totalKecil<<endl;

    laporan<<"Total Loker Sedang : "
           <<totalSedang<<endl;

    laporan<<"Total Loker Besar  : "
           <<totalBesar<<endl;

    laporan<<"Total Pendapatan Penitipan : Rp "
           <<totalPendapatanPenitipan<<endl;

    laporan<<"\n===== BARANG SEDANG DITITIPKAN =====\n";

    bool kosongPenitipan=true;

    for(int i=0;i<3;i++){

        for(int j=0;j<20;j++){

            if(penitipan[i][j].terisi){

                kosongPenitipan=false;

                laporan<<"Kode Tiket : "
                       <<penitipan[i][j].kodeTiket<<endl;

                laporan<<"Penitip    : "
                       <<penitipan[i][j].namaPenitip<<endl;

                laporan<<"Barang     : "
                       <<penitipan[i][j].namaBarang<<endl;

                laporan<<"Ukuran     : "
                       <<penitipan[i][j].ukuran<<endl;

                laporan<<"--------------------------\n";
            }
        }
    }

    if(kosongPenitipan)
        laporan<<"Tidak ada barang yang sedang dititipkan.\n";

    laporan<<"\n===== RIWAYAT PENITIPAN =====\n";

    laporan<<"---------------------------------------------------------\n";
    laporan<<"No\tKode Tiket\tBarang\tUkuran\tKeterangan\tBiaya\n";
    laporan<<"---------------------------------------------------------\n";

    for(int i=0;i<jumlahRiwayatPenitipan;i++){

        laporan<<i+1<<"\t"
               <<dataRiwayatPenitipan[i].kodeTiket<<"\t"
               <<dataRiwayatPenitipan[i].namaBarang<<"\t"
               <<dataRiwayatPenitipan[i].ukuran<<"\t"
               <<dataRiwayatPenitipan[i].keterangan<<"\tRp "
               <<dataRiwayatPenitipan[i].biaya<<endl;
    }

    laporan<<"---------------------------------------------------------\n";

    laporan.close();
}

};

class Pelanggan{
public:

    void lihatTarif(){

        cout<<"\n===== TARIF PARKIR =====\n";

        cout<<"Motor\n";
        cout<<"1 Jam Pertama  : Rp 2000\n";
        cout<<"Jam Berikutnya : Rp 1000\n\n";

        cout<<"Mobil\n";
        cout<<"1 Jam Pertama  : Rp 3000\n";
        cout<<"Jam Berikutnya : Rp 2000\n";

        cout<<"\n----- Keterangan Parkir Inap -----\n";
        cout<<"Jika kendaraan parkir 24 jam atau lebih,\n";
        cout<<"otomatis berstatus PARKIR INAP, dihitung:\n";
        cout<<"- Tiap 24 jam penuh : Motor Rp15.000/hari, Mobil Rp25.000/hari\n";
        cout<<"- Sisa jam (di bawah 24 jam) dihitung memakai\n";
        cout<<"  tarif normal per jam, lalu dijumlahkan.\n";
        cout<<"Contoh motor 27 jam = 1 hari(Rp15.000) + 3 jam(Rp4.000)\n";
        cout<<"       = Rp 19.000\n";
    }

    // ==========================================
    // MENAMPILKAN TARIF PENITIPAN BARANG
    // ==========================================
    void lihatTarifPenitipan(){

        cout<<"\n===== TARIF PENITIPAN BARANG =====\n";

        cout<<"Loker Kecil\n";
        cout<<"1 Jam Pertama  : Rp "<<tarifPertamaPenitipan(0)<<"\n";
        cout<<"Jam Berikutnya : Rp "<<tarifBerikutnyaPenitipan(0)<<"\n\n";

        cout<<"Loker Sedang\n";
        cout<<"1 Jam Pertama  : Rp "<<tarifPertamaPenitipan(1)<<"\n";
        cout<<"Jam Berikutnya : Rp "<<tarifBerikutnyaPenitipan(1)<<"\n\n";

        cout<<"Loker Besar\n";
        cout<<"1 Jam Pertama  : Rp "<<tarifPertamaPenitipan(2)<<"\n";
        cout<<"Jam Berikutnya : Rp "<<tarifBerikutnyaPenitipan(2)<<"\n";

        cout<<"\n----- Keterangan Penitipan Lama -----\n";
        cout<<"Jika barang dititipkan 24 jam atau lebih,\n";
        cout<<"otomatis berstatus PENITIPAN LAMA, dihitung:\n";
        cout<<"- Tiap 24 jam penuh : Kecil Rp"<<tarifFlatHarianPenitipan(0)
            <<"/hari, Sedang Rp"<<tarifFlatHarianPenitipan(1)
            <<"/hari, Besar Rp"<<tarifFlatHarianPenitipan(2)<<"/hari\n";
        cout<<"- Sisa jam (di bawah 24 jam) dihitung memakai\n";
        cout<<"  tarif normal per jam, lalu dijumlahkan.\n";
    }

    void lihatStruk(){

        cin.ignore(1000,'\n');

        string cari;

        cout<<"\nMasukkan Plat Nomor : ";
        getline(cin,cari);

        ifstream file("struk.txt");

        if(!file){

            cout<<"Belum ada struk tersimpan.\n";
            return;
        }

        string baris;
        string blok="";
        bool ditemukan=false;

        while(getline(file,baris)){

            if(baris==""){

                if(blok.find("Plat Nomor      : "+cari)!=string::npos){

                    cout<<"\n"<<blok;
                    ditemukan=true;
                }

                blok="";
            }
            else{
                blok+=baris+"\n";
            }
        }

        file.close();

        if(!ditemukan)
            cout<<"Struk untuk plat tersebut tidak ditemukan.\n";
    }

    // ==========================================
    // MENAMPILKAN STRUK PENITIPAN BERDASARKAN KODE TIKET
    // ==========================================
    void lihatStrukPenitipan(){

        cin.ignore(1000,'\n');

        string cari;

        cout<<"\nMasukkan Kode Tiket : ";
        getline(cin,cari);

        ifstream file("strukPenitipan.txt");

        if(!file){

            cout<<"Belum ada struk penitipan tersimpan.\n";
            return;
        }

        string baris;
        string blok="";
        bool ditemukan=false;

        while(getline(file,baris)){

            if(baris==""){

                if(blok.find("Kode Tiket      : "+cari)!=string::npos){

                    cout<<"\n"<<blok;
                    ditemukan=true;
                }

                blok="";
            }
            else{
                blok+=baris+"\n";
            }
        }

        file.close();

        if(!ditemukan)
            cout<<"Struk untuk kode tiket tersebut tidak ditemukan.\n";
    }

    // ==========================================
    // MENAMPILKAN SLOT YANG MASIH TERSEDIA (KOSONG)
    // ==========================================
    void lihatSlotTersedia(Petugas &p){

        cout<<"\n";
        cout<<"+=====================================================+\n";
        cout<<"|              SLOT PARKIR TERSEDIA                    |\n";
        cout<<"+=====================================================+\n";

        for(int i=0;i<3;i++){

            int kosong=0;

            for(int j=0;j<40;j++){
                if(!p.parkir[i][j].terisi) kosong++;
            }

            cout<<"\n  LANTAI "<<i+1
                <<"   [Kosong: "<<kosong<<"/40]\n";
            cout<<"  ---------------------------------------------------\n";

            if(kosong==0){
                cout<<"  (Tidak ada slot kosong di lantai ini)\n";
                continue;
            }

            int tampil=0;

            for(int j=0;j<40;j++){

                if(!p.parkir[i][j].terisi){

                    cout<<" [";

                    if(j+1<10) cout<<"0";
                    cout<<j+1<<"-K]";

                    tampil++;

                    if(tampil%8==0)
                        cout<<"\n";
                }
            }

            cout<<"\n";
        }

        cout<<"\n  Keterangan : [K] = Kosong / Tersedia\n";
        cout<<"+=====================================================+\n";
    }

    // ==========================================
    // MENAMPILKAN SLOT YANG SUDAH TERISI (TERPENUHI)
    // ==========================================
    void lihatSlotTerisi(Petugas &p){

        cout<<"\n";
        cout<<"+=====================================================+\n";
        cout<<"|              SLOT PARKIR TERISI                      |\n";
        cout<<"+=====================================================+\n";

        for(int i=0;i<3;i++){

            int terisi=0;

            for(int j=0;j<40;j++){
                if(p.parkir[i][j].terisi) terisi++;
            }

            cout<<"\n  LANTAI "<<i+1
                <<"   [Terisi: "<<terisi<<"/40]\n";
            cout<<"  ---------------------------------------------------\n";

            if(terisi==0){
                cout<<"  (Belum ada kendaraan di lantai ini)\n";
                continue;
            }

            for(int j=0;j<40;j++){

                if(p.parkir[i][j].terisi){

                    cout<<"  [Slot ";

                    if(j+1<10) cout<<"0";
                    cout<<j+1<<"] "
                        <<"Plat: "<<p.parkir[i][j].plat
                        <<" | Jenis: "<<p.parkir[i][j].jenis
                        <<endl;
                }
            }
        }

        cout<<"\n+=====================================================+\n";
    }

    // ==========================================
    // MENAMPILKAN LOKER PENITIPAN YANG MASIH TERSEDIA
    // ==========================================
    void lihatLokerTersediaPenitipan(Petugas &p){

        cout<<"\n";
        cout<<"+=====================================================+\n";
        cout<<"|           LOKER PENITIPAN TERSEDIA                   |\n";
        cout<<"+=====================================================+\n";

        for(int i=0;i<3;i++){

            int kosong=0;

            for(int j=0;j<20;j++){
                if(!p.penitipan[i][j].terisi) kosong++;
            }

            cout<<"\n  UKURAN "<<namaUkuranPenitipan(i)
                <<"   [Kosong: "<<kosong<<"/20]\n";
            cout<<"  ---------------------------------------------------\n";

            if(kosong==0){
                cout<<"  (Tidak ada loker kosong untuk ukuran ini)\n";
                continue;
            }

            int tampil=0;

            for(int j=0;j<20;j++){

                if(!p.penitipan[i][j].terisi){

                    cout<<" [";

                    if(j+1<10) cout<<"0";
                    cout<<j+1<<"-K]";

                    tampil++;

                    if(tampil%8==0)
                        cout<<"\n";
                }
            }

            cout<<"\n";
        }

        cout<<"\n  Keterangan : [K] = Kosong / Tersedia\n";
        cout<<"+=====================================================+\n";
    }

    // ==========================================
    // MENAMPILKAN LOKER PENITIPAN YANG SUDAH TERISI
    // ==========================================
    void lihatLokerTerisiPenitipan(Petugas &p){

        cout<<"\n";
        cout<<"+=====================================================+\n";
        cout<<"|           LOKER PENITIPAN TERISI                     |\n";
        cout<<"+=====================================================+\n";

        for(int i=0;i<3;i++){

            int terisi=0;

            for(int j=0;j<20;j++){
                if(p.penitipan[i][j].terisi) terisi++;
            }

            cout<<"\n  UKURAN "<<namaUkuranPenitipan(i)
                <<"   [Terisi: "<<terisi<<"/20]\n";
            cout<<"  ---------------------------------------------------\n";

            if(terisi==0){
                cout<<"  (Belum ada barang dititipkan pada ukuran ini)\n";
                continue;
            }

            for(int j=0;j<20;j++){

                if(p.penitipan[i][j].terisi){

                    cout<<"  [Loker ";

                    if(j+1<10) cout<<"0";
                    cout<<j+1<<"] "
                        <<"Kode: "<<p.penitipan[i][j].kodeTiket
                        <<" | Barang: "<<p.penitipan[i][j].namaBarang
                        <<endl;
                }
            }
        }

        cout<<"\n+=====================================================+\n";
    }

    // ==========================================
    // FITUR MEMBER: PELANGGAN MENGECEK POIN & STATUS
    // MEMBER MILIKNYA SENDIRI BERDASARKAN NO. HP
    // ==========================================
    void cekPoinMember(Petugas &p){

        cin.ignore(1000,'\n');

        string noHP;

        cout<<"\nMasukkan No. HP Member : ";
        getline(cin,noHP);

        int idx=p.cariMemberByHP(noHP);

        if(idx==-1){
            cout<<"\nNomor HP tersebut belum terdaftar sebagai member.\n";
            return;
        }

        cout<<"\n===== STATUS MEMBER =====\n";
        cout<<"Kode Member      : "<<p.listMember[idx].kodeMember<<endl;
        cout<<"Nama             : "<<p.listMember[idx].namaMember<<endl;
        cout<<"Poin Terkumpul   : "<<p.listMember[idx].poin<<endl;
        cout<<"Total Transaksi  : "<<p.listMember[idx].totalTransaksi<<endl;
        cout<<"Diskon setiap transaksi : "<<DISKON_MEMBER_PERSEN<<"%\n";
    }

    // ==========================================
    // MENU PELANGGAN KHUSUS LAYANAN PARKIR
    // ==========================================
    void menuPelangganParkir(Petugas &p){

        int pilih;

        do{

            cout<<"\n===== MENU PELANGGAN - PARKIR =====\n";
            cout<<"1. Lihat Tarif Parkir\n";
            cout<<"2. Lihat Denah Parkir\n";
            cout<<"3. Lihat Slot Tersedia\n";
            cout<<"4. Lihat Slot Terisi\n";
            cout<<"5. Cari Kendaraan\n";
            cout<<"6. Lihat Struk Parkir\n";
            cout<<"7. Kembali\n";
            cout<<"Pilih : ";
            cin>>pilih;

            switch(pilih){

            case 1:
                lihatTarif();
                break;

            case 2:
                p.tampilDenah();
                break;

            case 3:
                lihatSlotTersedia(p);
                break;

            case 4:
                lihatSlotTerisi(p);
                break;

            case 5:
                p.cariKendaraan();
                break;

            case 6:
                lihatStruk();
                break;

            case 7:
                cout<<"\nKembali ke menu utama pelanggan.\n";
                break;

            default:
                cout<<"Menu tidak tersedia.\n";
            }

        }while(pilih!=7);
    }

    // ==========================================
    // MENU PELANGGAN KHUSUS LAYANAN PENITIPAN BARANG
    // ==========================================
    void menuPelangganPenitipan(Petugas &p){

        int pilih;

        do{

            cout<<"\n===== MENU PELANGGAN - PENITIPAN BARANG =====\n";
            cout<<"1. Lihat Tarif Penitipan\n";
            cout<<"2. Lihat Denah Loker Penitipan\n";
            cout<<"3. Lihat Loker Penitipan Tersedia\n";
            cout<<"4. Lihat Loker Penitipan Terisi\n";
            cout<<"5. Cari Barang (Kode Tiket)\n";
            cout<<"6. Cari Barang berdasarkan Nama\n";
            cout<<"7. Lihat Struk Penitipan\n";
            cout<<"8. Kembali\n";
            cout<<"Pilih : ";
            cin>>pilih;

            switch(pilih){

            case 1:
                lihatTarifPenitipan();
                break;

            case 2:
                p.tampilDenahPenitipan();
                break;

            case 3:
                lihatLokerTersediaPenitipan(p);
                break;

            case 4:
                lihatLokerTerisiPenitipan(p);
                break;

            case 5:
                p.cariBarang();
                break;

            case 6:
                p.cariBarangByNama();
                break;

            case 7:
                lihatStrukPenitipan();
                break;

            case 8:
                cout<<"\nKembali ke menu utama pelanggan.\n";
                break;

            default:
                cout<<"Menu tidak tersedia.\n";
            }

        }while(pilih!=8);
    }

    // ==========================================
    // DISPATCHER MENU PELANGGAN
    // Berbeda dengan petugas (yang jenisnya sudah
    // ditentukan sejak didaftarkan admin), pelanggan
    // tidak punya jenis tetap, sehingga di sini
    // pelanggan memilih sendiri layanan mana yang mau
    // diakses. Struktur pemisahannya tetap sama seperti
    // petugas: menu Parkir dan menu Penitipan benar-benar
    // terpisah menjadi dua fungsi/submenu yang berbeda.
    // ==========================================
    void menuPelanggan(Petugas &p){

        int pilihLayanan;

        do{

            cout<<"\n===== MENU PELANGGAN =====\n";
            cout<<"1. Layanan Parkir\n";
            cout<<"2. Layanan Penitipan Barang\n";
            cout<<"3. Daftar Jadi Member\n";
            cout<<"4. Cek Poin Member\n";
            cout<<"5. Logout\n";
            cout<<"Pilih : ";
            cin>>pilihLayanan;

            switch(pilihLayanan){

            case 1:
                menuPelangganParkir(p);
                break;

            case 2:
                menuPelangganPenitipan(p);
                break;

            case 3:
                p.daftarMember();
                break;

            case 4:
                cekPoinMember(p);
                break;

            case 5:
                cout<<"\nLogout berhasil.\n";
                break;

            default:
                cout<<"\nMenu tidak tersedia.\n";
            }

        }while(pilihLayanan!=5);
    }
};

void Admin::laporan(Petugas &p){

    p.loadMember();

    cout<<"\n===== LAPORAN PARKIR =====\n";

    cout<<"Total Kendaraan Masuk : "
        <<p.totalMasuk<<endl;

    cout<<"Total Motor : "
        <<p.totalMotor<<endl;

    cout<<"Total Mobil : "
        <<p.totalMobil<<endl;

    cout<<"Total Pendapatan : Rp "
        <<p.totalPendapatan<<endl;

    cout<<"\n===== KENDARAAN SEDANG PARKIR =====\n";

    bool kosong=true;

    for(int i=0;i<3;i++){

        for(int j=0;j<40;j++){

            if(p.parkir[i][j].terisi){

                kosong=false;

                cout<<"Plat    : "
                    <<p.parkir[i][j].plat<<endl;

                cout<<"Jenis   : "
                    <<p.parkir[i][j].jenis<<endl;

                cout<<"Lantai  : "
                    <<i+1<<endl;

                cout<<"Slot    : "
                    <<j+1<<endl;

                cout<<"--------------------------\n";
            }
        }
    }

    if(kosong)
        cout<<"Tidak ada kendaraan yang sedang parkir.\n";

    cout<<"\n===== RIWAYAT (Keterangan: Parkir Biasa / Parkir Inap) =====\n";

    if(p.jumlahRiwayat==0){
        cout<<"Belum ada riwayat transaksi.\n";
    }
    else{

        cout<<"---------------------------------------------------------\n";
        cout<<"No\tPlat\tJenis\tKeterangan\tBiaya\n";
        cout<<"---------------------------------------------------------\n";

        for(int i=0;i<p.jumlahRiwayat;i++){

            cout<<i+1<<"\t"
                <<p.dataRiwayat[i].plat<<"\t"
                <<p.dataRiwayat[i].jenis<<"\t"
                <<p.dataRiwayat[i].keterangan<<"\tRp "
                <<p.dataRiwayat[i].biaya<<endl;
        }

        cout<<"---------------------------------------------------------\n";
    }

    cout<<"\n\n===== LAPORAN PENITIPAN BARANG =====\n";

    cout<<"Total Barang Dititipkan : "
        <<p.totalBarangMasuk<<endl;

    cout<<"Total Loker Kecil  : "
        <<p.totalKecil<<endl;

    cout<<"Total Loker Sedang : "
        <<p.totalSedang<<endl;

    cout<<"Total Loker Besar  : "
        <<p.totalBesar<<endl;

    cout<<"Total Pendapatan Penitipan : Rp "
        <<p.totalPendapatanPenitipan<<endl;

    cout<<"\n===== BARANG SEDANG DITITIPKAN =====\n";

    bool kosongPenitipan=true;

    for(int i=0;i<3;i++){

        for(int j=0;j<20;j++){

            if(p.penitipan[i][j].terisi){

                kosongPenitipan=false;

                cout<<"Kode Tiket : "
                    <<p.penitipan[i][j].kodeTiket<<endl;

                cout<<"Penitip    : "
                    <<p.penitipan[i][j].namaPenitip<<endl;

                cout<<"Barang     : "
                    <<p.penitipan[i][j].namaBarang<<endl;

                cout<<"Ukuran     : "
                    <<p.penitipan[i][j].ukuran<<endl;

                cout<<"--------------------------\n";
            }
        }
    }

    if(kosongPenitipan)
        cout<<"Tidak ada barang yang sedang dititipkan.\n";

    cout<<"\n===== RIWAYAT PENITIPAN =====\n";

    if(p.jumlahRiwayatPenitipan==0){
        cout<<"Belum ada riwayat penitipan.\n";
    }
    else{

        cout<<"---------------------------------------------------------\n";
        cout<<"No\tKode Tiket\tBarang\tUkuran\tKeterangan\tBiaya\n";
        cout<<"---------------------------------------------------------\n";

        for(int i=0;i<p.jumlahRiwayatPenitipan;i++){

            cout<<i+1<<"\t"
                <<p.dataRiwayatPenitipan[i].kodeTiket<<"\t"
                <<p.dataRiwayatPenitipan[i].namaBarang<<"\t"
                <<p.dataRiwayatPenitipan[i].ukuran<<"\t"
                <<p.dataRiwayatPenitipan[i].keterangan<<"\tRp "
                <<p.dataRiwayatPenitipan[i].biaya<<endl;
        }

        cout<<"---------------------------------------------------------\n";
    }

    cout<<"\n\n===== LAPORAN MEMBER =====\n";

    cout<<"Total Member Terdaftar   : "<<p.jumlahMember<<endl;
    cout<<"Total Diskon Diberikan   : Rp "<<p.totalDiskonDiberikan<<endl;
}

void menuAdmin(Admin &admin,Petugas &petugas){

    int pilih;

    do{

        cout<<"\n===== MENU ADMIN =====\n";
        cout<<"1. Lihat Laporan\n";
        cout<<"2. Tambah Petugas\n";
        cout<<"3. Hapus Petugas\n";
        cout<<"4. Edit Petugas\n";
        cout<<"5. Lihat Daftar Member\n";
        cout<<"6. Hapus Member\n";
        cout<<"7. Logout\n";
        cout<<"Pilih : ";
        cin>>pilih;

        switch(pilih){

        case 1:
            admin.laporan(petugas);
            break;

        case 2:
            petugas.tambahPetugas();
            break;

        case 3:
            petugas.hapusPetugas();
            break;

        case 4:
            petugas.editPetugas();
            break;

        case 5:
            petugas.tampilMember();
            break;

        case 6:
            petugas.hapusMember();
            break;

        case 7:
            cout<<"Logout berhasil.\n";
            break;

        default:
            cout<<"Menu tidak tersedia.\n";
        }

    }while(pilih!=7);
}

int main(){

    Admin admin;
    Petugas petugas;
    Pelanggan pelanggan;

    petugas.loadPetugas();
    petugas.loadMember();

    int pilih;

    do{

        cout<<"\n========== SISTEM PARKIR ==========\n";
        cout<<"1. Login Admin\n";
        cout<<"2. Login Petugas\n";
        cout<<"3. Menu Pelanggan\n";
        cout<<"4. Keluar\n";
        cout<<"Pilih : ";
        cin>>pilih;

        switch(pilih){

        case 1:

            if(admin.loginAdmin())
                menuAdmin(admin,petugas);
            else
                cout<<"Login gagal.\n";

            break;

        case 2:

            if(petugas.loginPetugas())
                petugas.menuPetugas();
            else
                cout<<"Login gagal.\n";

            break;

        case 3:

            pelanggan.menuPelanggan(petugas);

            break;

        case 4:

            cout<<"\nProgram selesai.\n";
            break;

        default:

            cout<<"\nPilihan tidak tersedia.\n";
        }

    }while(pilih!=4);

    return 0;
}
