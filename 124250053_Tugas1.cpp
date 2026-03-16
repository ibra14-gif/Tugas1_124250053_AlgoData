#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>

using namespace std;

struct Karyawan {
    int id;
    char nama[50];
};

struct Barang {
	char nama[50];
	int harga;
	int stok;
};

void tambahKaryawan() {
		FILE *fp;
		fp = fopen("karyawan.txt","a");
		int n;
		
		cout<<setfill('-')<<setw(5)<<' '<<"Tambah Data Karyawan"<<setfill('-')<<setw(5)<<' '<< endl;
		while(true){
			cout<<"Masukkan jumlah karyawan : "; 
			cin>> n;
			if(cin.fail()){
				cout<<"Mohon hanya masukkan berupa angka!"<<endl;
				cin.clear();
				cin.ignore(1000,'\n');
			}else{
				cin.ignore();
				break;
			}
		}
		//ini eror handilngnya kak, biar kalo input yang harusnya int tapi di isi huruf/karakter lain ga eror :))
		//eror handling ini aku pake berkali-kali di bawah, dimana ada input int, disitu ada eror handlingnya :))
		//semoga ga ada yang kelewat :))

		Karyawan *k = new Karyawan[n];

		for(int i=0;i<n;i++){
			cout<<"\nData ke "<<i+1<<endl;
			while(true){
				cout<<"ID: ";
				cin>>k[i].id;
				if(cin.fail()){
					cout<<"Mohon hanya isi dengan angka!"<<endl;
					cin.clear();
					cin.ignore(1000,'\n');
				}else{
					cin.ignore();
					break;
				}
			}
			cout<<"Nama: ";
			cin.getline(k[i].nama, 50);

			fprintf(fp,"%d\n%s\n",k[i].id,k[i].nama);
		}
		delete[] k;
		fclose(fp);
	}
	
void lihatKaryawan() {
    FILE *fp;
    fp = fopen("karyawan.txt","r");

    if(fp == NULL){
        cout<<"Belum ada karyawan yang terdaftar."<<endl;
        return;
    }

    Karyawan k[100];
    int n = 0;

    while(fscanf(fp, "%d\n", &k[n].id) == 1){
        fgets(k[n].nama, 50, fp);
        k[n].nama[strcspn(k[n].nama, "\n")] = '\0';
        n++;
    }
    //strcspn ini aku tau dari internet kak, awalnya kalo pake scanf itu kata setelah spasi ga kebaca, jadi buat nama yang dua kata gtu ga bisa,
    //trus aku cari tau disaranin pake fgets dengan tambahan strcspn itu buat cari posisi terakhir karakter newline atau \n,
    //trus ganti karakternya sama \0, nanti dia hapus newline yang di tambahin sama fgets(),
    //tujuannya biar stringnya bersih dan bisa di bandingin pakai strcmp() (contohnya ada di edit barang sama pencarian kak, di binary/sequential) 
    fclose(fp);

    if(n == 0){
        cout<<"\nBelum ada karyawan yang terdaftar."<<endl;
        return;
    }

    cout<<endl;
    cout<<setfill('=')<<setw(15)<<' '<<"Data Karyawan "<<setfill('=')<<setw(14)<<"="<<endl;
    cout<<right<<'+'<<setfill('-')<<setw(11)<<'+'<<setw(31)<<'+'<<endl;
    cout<<left<<"|"<<setfill(' ')<<setw(10)<<"ID"<<"|"<<setw(30)<<"Nama"<<"|"<<endl;
    cout<<right<<'+'<<setfill('-')<<setw(11)<<'+'<<setw(31)<<'+'<<endl;

    for(int i = 0; i < n; i++){
        cout<<left<<"|"<<setfill(' ')<<setw(10)<<k[i].id<<"|"<<setw(30)<<k[i].nama<<"|"<<endl;
    }
    cout<<right<<'+'<<setfill('-')<<setw(11)<<'+'<<setw(31)<<'+'<<endl;
}

void cariKaryawan() {
    FILE *fp;
    fp = fopen("karyawan.txt","r");

    Karyawan k[100];
    int n = 0;

    while(fscanf(fp, "%d\n", &k[n].id) == 1){
        fgets(k[n].nama, 50, fp);
        k[n].nama[strcspn(k[n].nama, "\n")] = '\0';
        n++;
    }
    fclose(fp);

    int id;
    bool ketemu = false;

    while(true){
        cout<<"Masukkan ID karyawan yang dicari: ";
        cin>>id;
        if(cin.fail()){
            cout<<"Mohon hanya masukkan berupa angka!"<<endl;
            cin.clear();
            cin.ignore(1000,'\n');
        }else{
            cin.ignore();
            break;
        }
    }
    cout<<endl;
    for(int i = 0; i < n; i++){
        if(k[i].id == id){
            cout<<"Data ditemukan!\n";
            cout<<right<<'+'<<setfill('-')<<setw(20)<<'+'<<endl;
            cout<<"ID  : "<<k[i].id<<endl;
            cout<<"Nama: "<<k[i].nama<<endl;
            cout<<right<<'+'<<setfill('-')<<setw(20)<<'+'<<endl;
            ketemu = true;
            break;
        }
    }

    if(!ketemu)
        cout<<"Data karyawan tidak ditemukan\n";
}
	
void tambahBarang() {
	FILE *fp;
	fp = fopen("barang.txt","a");
	
	int n;
	cout<<setfill('-')<<setw(5)<<' '<<"Tambah Data Barang"<<setfill('-')<<setw(5)<<' '<<endl;
	while(true){
			cout<<"Masukkan jumlah barang : "; 
			cin>>n;
			if(cin.fail()){
				cout<<"Hanya masukkan berupa angka!"<<endl;
				cin.clear();
				cin.ignore(1000,'\n');
			}else{
				cin.ignore();
				break;
			}
		}
	Barang *b = new Barang[n];
	
	for(int i=0;i<n;i++) {
		cout<<endl;
		cout<<setfill('-')<<setw(25)<<'-'<<endl;
		cout<<"Barang ke-"<<i+1<<endl;
		cout<<"Nama Barang : ";
		cin.getline(b[i].nama,50);
		
		while(true){
			cout<<"Harga Barang : ";
			cin>>b[i].harga;
			if(cin.fail()){
				cout<<"Hanya masukkan berupa angka!"<<endl;
				cin.clear();
				cin.ignore(1000,'\n');
			}else{
				cin.ignore();
				break;
			}
		}
		while(true){
			cout<<"Stok Barang : ";
			cin>>b[i].stok;
			if(cin.fail()){
				cout<<"Hanya masukkan berupa angka!"<<endl;
				cin.clear();
				cin.ignore(1000,'\n');
			}else{
				cin.ignore();
				break;
			}
		}
	
		fprintf(fp,"%s\n%d\n%d\n",b[i].nama,b[i].harga,b[i].stok);
		}
	delete[] b;
	fclose(fp);
	}
	
void bubbleSort(Barang b[], int n){
    for(int i=0;i<n-1;i++){
        for(int j=0;j<n-i-1;j++){
            if(b[j].harga > b[j+1].harga){
                Barang temp = b[j];
                b[j] = b[j+1];
                b[j+1] = temp;
            }
        }
    }
}

void quickSort(Barang b[], int low, int high){
    int i=low, j=high;
    int pivot = b[(low+high)/2].harga;

    while(i<=j){
        while(b[i].harga > pivot) i++;
        while(b[j].harga < pivot) j--;

        if(i<=j){
            Barang temp=b[i];
            b[i]=b[j];
            b[j]=temp;
            i++; j--;
        }
    }

    if(low<j) quickSort(b,low,j);
    if(i<high) quickSort(b,i,high);
}
	
void lihatBarang() {
    FILE *fp;
    fp = fopen("barang.txt","r");
    
    if(fp == NULL){
        cout << "File barang tidak ditemukan atau belum ada data.\n";
        return;
    }
    
    Barang b[100];
    int n = 0;

    while(fgets(b[n].nama, 50, fp) != NULL){
        b[n].nama[strcspn(b[n].nama, "\n")] = '\0';
        fscanf(fp, "%d\n%d\n", &b[n].harga, &b[n].stok);
        n++;
    }
    fclose(fp);
    
    if(n == 0){
        cout << "Belum ada data barang.\n";
        return;
    }
    
    int pilihan;
    cout << "\nPILIH METODE SORTING : " << endl;
    cout << "1. Ascending  (Bubble Sort)" << endl;
    cout << "2. Descending (Quick Sort)" << endl;
    cout << "Pilih sorting: ";
    cin >> pilihan;
    
    while(cin.fail() || (pilihan != 1 && pilihan != 2)){
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Pilihan anda tidak valid! Mohon hanya masukkan angka 1 atau 2: ";
        cin >> pilihan;
    }
    cin.ignore();

    if(pilihan == 1)
        bubbleSort(b, n);
    else
        quickSort(b, 0, n-1);

    cout<<endl;
    cout<<setfill('-')<<setw(40)<<'-'<< endl;
    cout<<left<<setfill(' ')<<setw(20)<<"Nama"<<setw(10)<<"Harga"<<setw(10)<<"Stok"<<endl;
    cout<<setfill('-')<<setw(40)<<'-'<<endl;

    for(int i = 0; i < n; i++){
        cout<<left<<setfill(' ')<<setw(20)<<b[i].nama<<setw(10)<<b[i].harga<<setw(10)<<b[i].stok<<endl;
    }
    cout<<setfill('-')<<setw(40)<<'-'<<endl;
}
	
void editBarang(){
    FILE *fp = fopen("barang.txt","r");
    if(fp == NULL){
        cout<<"Belum ada data barang.\n";
        return;
    }
    
    Barang b[100];
    int n=0;
	
    while(fgets(b[n].nama, 50, fp) != NULL){
        b[n].nama[strcspn(b[n].nama, "\n")] = '\0';
        fscanf(fp, "%d\n%d\n", &b[n].harga, &b[n].stok);
        n++;
    }
    fclose(fp);

    char nama[50];
    cout<<"Nama barang yang mau diedit: ";
    cin.getline(nama, 50);

    bool ketemu = false;

    for(int i=0;i<n;i++){
        if(strcmp(b[i].nama,nama)==0){
            ketemu = true;

            cout<<"\nData ditemukan!\n";
            cout<<"Nama barang   : "<<b[i].nama<<endl;
            cout<<"Harga barang  : "<<b[i].harga<<endl;
            cout<<"Stok saat ini : "<<b[i].stok<<endl;
            
            cout<<endl;
            cout<<"Masukkan data baru!"<<endl;
            cout<<"Nama barang: ";
            cin.getline(b[i].nama, 50);
            while(true){
                cout<<"Harga barang: ";
                cin>>b[i].harga;
                if(cin.fail()){
                    cout<<"Masukkan harga barang berupa angka!"<<endl;
                    cin.clear();
                    cin.ignore(1000,'\n');
                }else{
                    cin.ignore();
                    break;
                }
            }
            while(true){
                cout<<"Stok barang: ";
                cin>>b[i].stok;
                if(cin.fail()){
                    cout<<"Masukkan stok barang berupa angka!"<<endl;
                    cin.clear();
                    cin.ignore(1000,'\n');
                }else{
                    cin.ignore();
                    break;
                }
            }
        }
    }

    if(!ketemu){
        cout<<"\nBarang tidak tersedia!\n";
        return; 
    }

    cout<<"\nData berhasil diupdate!"<<endl;
    fp = fopen("barang.txt","w");
    for(int i=0;i<n;i++){
        fprintf(fp,"%s\n%d\n%d\n",b[i].nama,b[i].harga,b[i].stok);
    }
    fclose(fp);
}
	
void sequentialSearch(){
    FILE *fp = fopen("barang.txt","r");
    Barang b;
    char nama[50];
    bool found=false;

    cout<<"Nama barang: ";
    cin.getline(nama, 50);

    while(fgets(b.nama, 50, fp) != NULL){
        b.nama[strcspn(b.nama, "\n")] = '\0';
        fscanf(fp, "%d\n%d\n", &b.harga, &b.stok);

        if(strcmp(b.nama,nama)==0){
            cout<<"\nData ditemukan\n";
            cout<<right<<'+'<<setfill('-')<<setw(20)<<'+'<<endl;
            cout<<"Nama  : "<<b.nama<<endl;
            cout<<"Harga : "<<b.harga<<endl;
            cout<<"Stok  : "<<b.stok<<endl;
            cout<<right<<'+'<<setfill('-')<<setw(20)<<'+'<<endl;
            found=true;
        }
    }
    if(!found)
        cout<<"Data tidak ditemukan\n";
    fclose(fp);
}

void binarySearchBarang(){
    FILE *fp = fopen("barang.txt","r");
    Barang b[100];
    int n=0;

    while(fgets(b[n].nama, 50, fp) != NULL){
        b[n].nama[strcspn(b[n].nama, "\n")] = '\0';
        fscanf(fp, "%d\n%d\n", &b[n].harga, &b[n].stok);
        n++;
    }
    fclose(fp);

    for(int i=0;i<n-1;i++){
        for(int j=0;j<n-i-1;j++){
            if(strcmp(b[j].nama,b[j+1].nama) > 0){
                Barang temp=b[j];
                b[j]=b[j+1];
                b[j+1]=temp;
            }
        }
    }

    char cari[50];
    cout<<"Masukkan nama barang: ";
    cin.getline(cari, 50);

    int kiri=0, kanan=n-1, tengah;
    bool found=false;

    while(kiri<=kanan){
        tengah=(kiri+kanan)/2;
        int hasil=strcmp(cari,b[tengah].nama);

        if(hasil==0){
            cout<<"\nData ditemukan\n";
            cout<<right<<'+'<<setfill('-')<<setw(20)<<'+'<<endl;
            cout<<"Nama  : "<<b[tengah].nama<<endl;
            cout<<"Harga : "<<b[tengah].harga<<endl;
            cout<<"Stok  : "<<b[tengah].stok<<endl;
            cout<<right<<'+'<<setfill('-')<<setw(20)<<'+'<<endl;
            found=true;
            break;
        }
        else if(hasil < 0)
            kanan=tengah-1;
        else
            kiri=tengah+1;
    }

    if(!found)
        cout<<"Data tidak ditemukan\n";
}

void menuAdmin() {
	int pilih;
	do{
		cout<<endl;
		cout<<setfill('=')<<setw(25)<<'='<<endl;
		cout<<setfill(' ')<<setw(10)<<"Selamat datang Admin!"<<endl;
		cout<<setfill('=')<<setw(25)<<'='<<endl;
		cout<<"1. Tambah data karyawan \n2. Lihat data karyawan \n3. Searching data karyawan \n4. Logout" << endl;
		cout<<setfill('=')<< setw(25)<<'='<<endl;
		while(true){
			cout<<"Pilih menu : "; 
			cin>>pilih;
			if(cin.fail() || (pilih!=1 && pilih!=2 && pilih!=3 && pilih!=4)){
				cout<<"Mohon hanya masukkan berupa angka yang tersedia yaa!"<<endl;
				cin.clear();
				cin.ignore(1000,'\n');
			}else{
				cin.ignore();
				break;
			}
		}
		
		switch (pilih) {
			case 1:
				tambahKaryawan();
				break;
			case 2:
				lihatKaryawan();
				break;
			case 3:
				cariKaryawan();
				break;
			}
	}while(pilih!=4);
}	

void menuKaryawan() {
	int pilih;
	do{
		cout<<endl;
		cout<<setfill('=')<<setw(25)<<'='<<endl;
		cout<<setfill(' ')<<setw(19)<<"Halo Karyawan!"<<endl;
		cout<<setfill('=')<<setw(25)<<'='<<endl;
		cout<<"1. Tambah data barang \n2. Lihat data barang \n3. Edit data barang \n4. Cari data barang \n5. Logout"<<endl;
		cout<<setfill('=')<< setw(25)<<'='<<endl;
		while(true){
			cout<<"Pilih menu : "; 
			cin>>pilih;
			if(cin.fail()){
				cout<<"Mohon masukkan angka sesuai pilihan menu yang ada."<<endl;
				cin.clear();
				cin.ignore(1000,'\n');
			}else{
				cin.ignore();
				break;
			}
		}
		switch (pilih) {
			case 1:
				tambahBarang();
				break;
			case 2:
				lihatBarang();
				break;
			case 3:
				editBarang();
				break;
			case 4:
				{
                int metode;

                cout<<"\nMetode Pencarian\n";
                cout<<"1. Sequential Search\n";
                cout<<"2. Binary Search\n";
                cout<<"Pilih: ";
                cin>>metode;
				cin.ignore();
                if(metode==1)
                    sequentialSearch();
                else if(metode==2)
                    binarySearchBarang();
                else
                    cout<<"Pilihan tidak tersedia\n";

                break;
            }
		}
	}while(pilih!=5);
}


int main() {
	int pilih;
	string user, pass;
	do{
	cout<<endl;
    cout<<setfill('=')<<setw(11)<<' '<<"WELCOME TO COCOA HEAVEN "<<setfill('=')<<setw(11)<<' '<<endl;
	cout<<"1. Login Admin \n2. Karyawan \n3. Keluar"<<endl;
	cout<<setfill('=')<<setw(46)<<' '<<endl;
	while(true){
		cout<<"Masukkan pilihan menu : ";
		cin>>pilih;
		if(cin.fail() || (pilih!=1 && pilih!=2 && pilih!=3)){
			cout<<"Mohon hanya masukkan berupa angka yang tersedia yaa!"<<endl;
			cin.clear();
			cin.ignore(1000,'\n');
		}else{
			cin.ignore();
			break;
		}
	}
	
	switch (pilih) {
		case 1:
			cout<<endl;
			cout<<setfill('=')<<setw(11)<<' '<<"Login Admin"<<setfill('=')<<setw(11)<<' '<<endl;
			{
				int kesempatan=5;
				cout<<"Kesempatan Login : "<<kesempatan<<endl;
				while(kesempatan>0){
					cout<<"Masukkan Username Anda : "; 
					cin>>user;
					cout<<"Masukkan Password Anda : "; 
					cin>>pass;
					
					if (user=="admin" && pass=="123"){
						menuAdmin();
						break;
					}else{
						kesempatan--;
						cout<<"Username atau Password salah! Kesempatan login anda sisa-"<<kesempatan<<endl;
						cout<<endl;
					}
				}
				if(kesempatan==0){
					cout<<endl;
					cout<<"Kesempatan habis, Jika anda bukan admin, mohon untuk tidak masuk ke dalam program!"<<endl;
					break;
				}
			}
			break;
		case 2:
			cout<<endl;
			menuKaryawan();
			break;
		case 3:
			cout<<endl;
			cout<<"Terimakasih telah menggunakan program, have a nice day! :)"<<endl;
			break;
		}
	}while(pilih!=3);
}
