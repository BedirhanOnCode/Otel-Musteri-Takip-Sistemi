#include<stdio.h>
#include<string.h>
#include<conio.h>

struct Musteri{
	char musteriAdi[20];
	char musteriSoyadi[20];
	unsigned long long TC;
	char tarih[20];
	int durum;
};
 
int main(){
	int musteriBilgiBoyutu, dosyaIsaretcisi, menu, i, odaNum, araMenu, bayrak, bayrak2=0;
	struct Musteri musteriler[10]={0};
	unsigned long long tcOdaDegis, tcCikis;
	char ch, musteriCikisTarihi[20], aramaSoyadi[20], aramaTarih[20];;
	araMenu=0;
	float dolulukOran, doluOda=0, bosOda=0;
	FILE* musteriKaydiDD;
	FILE* musteriCikislariDD;
	musteriBilgiBoyutu=sizeof(musteriler[0]);
	
	musteriKaydiDD = fopen("Musterikayitlari.txt" , "rb");
	if(musteriKaydiDD==NULL){
		printf("Kayit Dosyasi Acilmadi");
	}
	for(i=0;i<10;i++){
		dosyaIsaretcisi=i*musteriBilgiBoyutu;
		fseek(musteriKaydiDD, dosyaIsaretcisi, SEEK_SET);
		fread(&musteriler[i], musteriBilgiBoyutu, 1, musteriKaydiDD);
	}
	musteriCikislariDD = fopen("musteriCikislari.txt" , "r+");
	if( musteriCikislariDD == NULL ){
		printf( "Musteri cikislarinin kayit dosyasi acilamadi!\n" );
	}
	fclose( musteriCikislariDD );
	fclose(musteriKaydiDD);
	while(1){
		printf("1) Yeni musteri kayit\n");
		printf("2) Oda degisikligi\n");
		printf("3) Kayitlari goster\n");
		printf("4) Musteri cikis\n");
		printf("5) Arama\n");
		printf("6) Doluluk\n");
		printf("7) Arsiv\n");
		printf("8) Cikis\n");
		
		scanf("%d" , &menu);
		if(menu==8){
			break;
		}
		while(menu==1){
		
			printf("Oda numarasini giriniz: ");
			scanf("%d" , &odaNum);
			if(odaNum>10||odaNum<1){
				printf("Lutfen gecerli bir oda numarasi giriniz!\n");
				continue;
			}
			if(musteriler[odaNum-1].durum==1){
				printf("kiralanmak istenen oda dolu.\n");
				printf("1) Baska bir oda sec\n");
				printf("2) Ana menu\n");
				araMenu=0;
				while(araMenu!=1&&araMenu!=2){
					scanf("%d" , &araMenu);
				}
				if(araMenu==1){
					continue;
				}else if(araMenu==2){
					break;
				}
			}
			printf("Musteri kimlik numarasini giriniz: ");
			scanf("%llu" , &musteriler[odaNum-1].TC);
			araMenu=0;
			for(i=0;i<10;i++){
				if(musteriler[odaNum-1].TC==musteriler[i].TC&&(odaNum-1)!=i){
					printf("Boyle bir musteri su an otelde kalmaktadir!\n\n");
					musteriler[odaNum-1].TC=0;
					printf("1) Yeni giris\n");
					printf("2) Ana menu\n");
					while(araMenu!=1&&araMenu!=2){
						scanf("%d" , &araMenu);
					}
					if(araMenu==1){
						break;
					}
					if(araMenu==2){
						break;
					}
				}	
			}
			if(araMenu==1){
				continue;
			}
			if(araMenu==2){
				break;			
			}	
			printf("Musteri adini giriniz: ");
			scanf("%s" , musteriler[odaNum-1].musteriAdi);
			printf("Musteri soyadini giriniz: ");
			scanf("%s" , musteriler[odaNum-1].musteriSoyadi);
			printf("Musteri gelis tarihini giriniz(Gun.Ay.Yil): ");
			scanf("%s" , musteriler[odaNum-1].tarih);
			musteriler[odaNum-1].durum=1;
			musteriKaydiDD = fopen("Musterikayitlari.txt" , "ab");
				if(musteriKaydiDD==NULL){
					printf("Kayit Dosyasi Acilamadi");
				}
			dosyaIsaretcisi=(odaNum-1)*musteriBilgiBoyutu;
			fseek(musteriKaydiDD, dosyaIsaretcisi, SEEK_SET);
			fwrite(&musteriler[odaNum-1], musteriBilgiBoyutu, 1, musteriKaydiDD);
			fclose(musteriKaydiDD);
			printf("Kayit islemi basarili!\n");
			printf("1) Yeni musteri kaydi\n");
			printf("2) Ana menu\n");
			araMenu=0;
			while(araMenu!=1&&araMenu!=2){
				scanf("%d" , &araMenu);
			
			}
			if(araMenu==1){
				continue;
			}else if(araMenu==2){
				break;
		
			}
			
		}
		while(menu==2){
			printf("Oda degisikligi yapilacak musteri kimlik numarasi giriniz: ");
			scanf("%llu" , &tcOdaDegis);
			bayrak=0;
			for(i=0;i<10;i++){
				if(tcOdaDegis==musteriler[i].TC){
					bayrak=1;
					
					do{
						printf("Gecmek istedigi odanin numarasini giriniz: ");
						scanf("%d" , &odaNum);
						if(musteriler[odaNum-1].durum==1){
							odaNum=0;
							printf("Kalmak istediginiz oda dolu!\n");
							printf("1) Baska bir oda sec\n");
							printf("2) Ana menu\n");
							araMenu=0;
							while(araMenu!=1&&araMenu!=2){
								scanf("%d" , &araMenu);
							}
							if(araMenu==1){
								continue;
							}else if(araMenu==2){
								break;
							}
						}
						strcpy(musteriler[odaNum-1].musteriAdi , musteriler[i].musteriAdi);
						strcpy(musteriler[odaNum-1].musteriSoyadi , musteriler[i].musteriSoyadi);
						strcpy(musteriler[odaNum-1].tarih , musteriler[i].tarih);
						musteriler[odaNum-1].TC = musteriler[i].TC;
						musteriler[i].durum=0;
						strcpy(musteriler[i].musteriAdi , "");
						strcpy(musteriler[i].musteriSoyadi , "");
						strcpy(musteriler[i].tarih , "");
						musteriler[i].TC=0;
						musteriler[odaNum-1].durum=1;
						
						musteriKaydiDD = fopen("Musterikayitlari.txt" , "rb+");
						dosyaIsaretcisi = (odaNum-1)*musteriBilgiBoyutu;
						fseek( musteriKaydiDD , dosyaIsaretcisi , SEEK_SET);
						fwrite( &musteriler[odaNum-1] , musteriBilgiBoyutu , 1 , musteriKaydiDD );
						dosyaIsaretcisi = i*musteriBilgiBoyutu;
						fseek( musteriKaydiDD , dosyaIsaretcisi , SEEK_SET);
						fwrite( &musteriler[i] , musteriBilgiBoyutu , 1 , musteriKaydiDD );
						fclose(musteriKaydiDD);
						
						printf("Oda degisikligi islemi basarili!\n");
						printf("1) Baska bir oda degisiklgi islemi\n");
						printf("2) Ana menu\n");
						araMenu=0;
						while(araMenu!=1&&araMenu!=2){
							scanf("%d" , &araMenu);
						}
						if(araMenu==1){
							i=9;
							araMenu=0;
						}else if(araMenu==2){
							i=9;
							break;
						}
					}while(odaNum<1||odaNum>10);
					
				}
	
			}
			if(bayrak==0){
				printf("boyle bir musteri otelde kalmamaktadir.\n\n");
				printf("1) Baska bir giris\n");
				printf("2) Ana menu\n");
				araMenu=0;
				while(araMenu!=1&&araMenu!=2){
					scanf("%d" , &araMenu);
				}
				if(araMenu==1){
					continue;
				}
				if(araMenu==2){
					break;
				}
			}
			if(araMenu==2){
				break;
			}
		}
		while(menu==3){
			printf("Dolu oda bilgileri gosterilmekte:\n");
			bayrak=0;
			for(i=0;i<10;i++){
				if(musteriler[i].durum==1){
					printf("Oda Numarasi: %d\n\n" , i+1);
					printf("Musteri Kimlik Numarasi: %llu\n" , musteriler[i].TC);
					printf("Musteri Adi: %s\n" , musteriler[i].musteriAdi);
					printf("Musteri Soyadi: %s\n" , musteriler[i].musteriSoyadi);
					printf("Gelis Tarihi: %s\n\n" , musteriler[i].tarih);
					bayrak=1;
				}
			}
			if(bayrak==0){
				printf("Tum odalar bos!\n");
			}
			printf("Ana menuye donmek icin Enter tusuna basiniz...\n");
			getchar();
			getchar();
			break;
		}
		while(menu==4){
			
			printf("Cikisini yapmak istediginiz musterinin kimlik numarasini giriniz: ");
			scanf("%llu" , &tcCikis);
			bayrak=0;
			for(i=0;i<10;i++){
				if(tcCikis==musteriler[i].TC){
					printf( "Musteri cikis tarihini giriniz: " );
					scanf( "%s" , musteriCikisTarihi );
					musteriCikislariDD = fopen( "musteriCikislari.txt" , "a");
					fprintf( musteriCikislariDD , "Musteri Adi: %s\n" , musteriler[i].musteriAdi );
					fprintf( musteriCikislariDD , "Musteri Soyadi: %s\n" , musteriler[i].musteriSoyadi );
					fprintf( musteriCikislariDD , "Musteri Kimlik Numarasi: %llu\n" , musteriler[i].TC );
					fprintf( musteriCikislariDD , "Musteri Gelis Tarihi: %s\n" , musteriler[i].tarih );
					fprintf( musteriCikislariDD , "Musteri Cikis Tarihi: %s\n\n" , musteriCikisTarihi );
					fclose( musteriCikislariDD );
					musteriler[i].durum=0;
					strcpy(musteriler[i].musteriAdi , "");
					strcpy(musteriler[i].musteriSoyadi , "");
					strcpy(musteriler[i].tarih , "");
					musteriler[i].TC=0;
					bayrak=1;
					musteriKaydiDD = fopen("Musterikayitlari.txt" , "rb+");
					dosyaIsaretcisi = i*musteriBilgiBoyutu;
					fseek( musteriKaydiDD , dosyaIsaretcisi , SEEK_SET);
					fwrite( &musteriler[i] , musteriBilgiBoyutu , 1 , musteriKaydiDD );
					fclose(musteriKaydiDD);
					printf("Musteri cikisi basariyla gerceklestirildi!\n");
					printf("1) Baska bir cikis islemi\n");
					printf("2) Ana menu\n");
					araMenu=0;
					while(araMenu!=1&&araMenu!=2){
						scanf("%d" , &araMenu);
					}
					if(araMenu==1){
						araMenu=0;
						i=9;
					}else if(araMenu==2){
						i=9;
						break;
					}
				}
			}
			if(bayrak==0){
				printf("Otelde boyle bir musteri yok!\n");
				printf("1) Baska bir cikis islemi\n");
				printf("2) Ana menu\n");
				araMenu=0;
				while(araMenu!=1&&araMenu!=2){
					scanf("%d" , &araMenu);
				}
				if(araMenu==1){
					araMenu=0;
					continue;
				}else if(araMenu==2){
					break;
				}
			}
			if(araMenu==2){
				break;
			}			
		}
		while(menu==5){
			printf("Hangi bigiye gore arama yapacaksiniz?\n\n");
			printf("1) Oda numarasina gore\n");
			printf("2) Soyada gore\n");
			printf("3) Gelis tarihine gore\n");
			printf("4) Ana Menu\n");
			araMenu=0;
			scanf("%d" , &araMenu);
			while(araMenu==1){
				printf("Oda numarasini giriniz: ");
				do{
					scanf("%d" , &odaNum);
				}while(odaNum<1||odaNum>10);
				if(musteriler[odaNum-1].durum==0){
					printf("Bu odada kimse kalmamaktadir!\n");
					printf("Bir ust menuye donmek icin Enter tusuna basiniz...\n");
					getchar();
					getchar();
					break; 
					
				}
				printf("Musteri Kimlik Numarasi: %llu\n" , musteriler[odaNum-1].TC);
				printf("Musteri Adi: %s\n" , musteriler[odaNum-1].musteriAdi);
				printf("Musteri Soyadi: %s\n" , musteriler[odaNum-1].musteriSoyadi);
				printf("Gelis Tarihi: %s\n\n" , musteriler[odaNum-1].tarih);
				printf("Bir ust menuye donmek icin Enter tusuna basiniz...\n");
				getchar();
				getchar();
				break; 
			}
			while(araMenu==2){
				printf("Musteri soyadi giriniz: ");
				scanf("%s" , aramaSoyadi);
				bayrak=0;
				for(i=0;i<10;i++){
					if(!strcmp(aramaSoyadi , musteriler[i].musteriSoyadi)){
						bayrak=1;
						printf("Musteri oda numarasi: %d\n" , i+1);
						printf("Musteri Kimlik Numarasi: %llu\n" , musteriler[i].TC);
						printf("Musteri Adi: %s\n" , musteriler[i].musteriAdi);
						printf("Musteri Soyadi: %s\n" , musteriler[i].musteriSoyadi);
						printf("Gelis Tarihi: %s\n\n" , musteriler[i].tarih);
					}
				}
				if(bayrak==0){
					printf("Bu soyad ile kayitli bir musteri bulunmamaktadir.\n");
				}
				printf("Bir ust menuye donmek icin Enter tusuna basiniz...\n");
				getchar();
				getchar();
				break;
			}
			while(araMenu==3){
				printf("Musteri gelis tarihini giriniz: ");
				scanf("%s" , aramaTarih);
				bayrak=0;
				for(i=0;i<10;i++){
					if(!strcmp(aramaTarih , musteriler[i].tarih)){
						bayrak=1;
						printf("Musteri oda numarasi: %d\n" , i+1);
						printf("Musteri Kimlik Numarasi: %llu\n" , musteriler[i].TC);
						printf("Musteri Adi: %s\n" , musteriler[i].musteriAdi);
						printf("Musteri Soyadi: %s\n" , musteriler[i].musteriSoyadi);
						printf("Gelis Tarihi: %s\n\n" , musteriler[i].tarih);
					}
				}
				if(bayrak==0){
					printf("Bu tarihte kimse otele gelmemistir\n");
				}
				printf("Bir ust menuye donmek icin Enter tusuna basiniz...\n");
					getchar();
					getchar();
					break;
			}
			if(araMenu==4){
				break;
			}
		}
		while(menu==6){
			printf("1) Doluluk orani\n");
			printf("2) Bos odalar\n");
			printf("3) Dolu odalar\n");
			printf("4) Ana menu\n");
			araMenu=0;
			bosOda=0;
			doluOda=0;
			dolulukOran=0;
			for(i=0;i<10;i++){
				if(musteriler[i].durum==1){
					doluOda++;
				}
				if(musteriler[i].durum==0){
					bosOda++;
				}
			}
			dolulukOran=(doluOda/(doluOda+bosOda))*100;
			scanf("%d" , &araMenu);
			while(araMenu==1){
				printf("Doluluk orani: %% %.2f\n" , dolulukOran);
				printf("Bir ust menuye donmek icin Enter tusuna basiniz...\n");
				getchar();
				getchar();
				break;		
			}
			while(araMenu==2){
				printf("Bos odalar: \n");
				bayrak=0;
				for(i=0;i<10;i++){
					if(musteriler[i].durum==0){
						bayrak=1;
						printf("Oda no: %d\n" , i+1);
					}
				}
				if(bayrak==0){
					printf("Bos oda yok!\n");
				}
				printf("Bir ust menuye donmek icin Enter tusuna basiniz...\n");
				getchar();
				getchar();
				break;
			}
			while(araMenu==3){
				printf("Dolu odalar: \n");
				bayrak=0;
				for(i=0;i<10;i++){
					if(musteriler[i].durum==1){
						bayrak=1;
						printf("Oda no: %d\n" , i+1);
					}
				}
				if(bayrak==0){
					printf("Dolu oda yok!\n");
				}
				printf("Bir ust menuye donmek icin Enter tusuna basiniz...\n");
				getchar();
				getchar();
				break;
			}
			if(araMenu==4){
				break;
			}
		}
		while(menu==7){
			
			printf( "Cikisi yapilan musterilerin bilgileri gosteriliyor: \n" );
			musteriCikislariDD = fopen( "musteriCikislari.txt"  , "r");
			while((ch = fgetc(musteriCikislariDD)) != EOF){
				putchar(ch);
			}
			printf("Ana menuye donmek icin Enter tusuna basiniz...\n");
			getchar();
			getchar();
			break;
			
		}
	}
	
	return 0;
}
