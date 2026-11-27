#include<stdio.h>
#include<stdlib.h>

typedef struct {
	char hoten[30];
	int  masv;
	float d1, d2, d3; 
}Data;

typedef struct tagNode{
	Data infor;
	struct tagNode *next;
    struct tagNode *prev; 
}Node;

typedef struct{
	Node*pHead;
	Node*pTail;
	int spt; 
}LList;

void initList(LList *L){
	L->pHead=NULL;
	L->pTail=NULL;
	L->spt=0; 
} 

int emptyList(LList L){
	return (L.spt ==0); 
} 

void insert_Head(LList*L,Data x){
	Node*pp;
	pp=(Node*)malloc(sizeof(Node));
	pp->infor = x;
	pp->next = NULL;
	pp->prev = NULL;
	if(emptyList(*L)){
		L->pHead = pp;
		L->pTail =pp; 
	}
	else{
		L->pHead->prev=pp;
		pp->next=L->pHead;
		L->pHead=pp;
	} 
	L->spt++; 
} 

void insert_Tail(LList *L, Data x){
	Node*pp = (Node*) malloc(sizeof(Node));
	pp->infor = x;
	pp->next = NULL;
	pp->prev = NULL;
	if(emptyList(*L)){
		L->pHead = pp;
		L->pTail =pp; 
	}
	else{
		L->pTail->next=pp;
		pp->prev=L->pTail;
		L->pTail=pp;
		 
	} 
	L->spt++; 
} 

Node*timNode(LList L, int masv){
	Node*pp =L.pHead;
	while(pp!=NULL && pp->infor.masv != masv)
		pp = pp->next;
	return pp;	
}

void insert_After(LList *L,Node*q, Data x){
	Node *pp = (Node*) malloc(sizeof(Node));
	pp->infor =x;
	pp->prev = q;
    pp->next = q->next;
    
	if (q->next != NULL) {
        q->next->prev = pp;
    } else {
        L->pTail = pp;
    }	
	q->next = pp;

    L->spt++; 
} 

void nhap(Data*x){
	printf("Nhap ma sv:");
	scanf("%d",&(x->masv));
	if(x->masv >0){
		printf("Nhap ma sv:");
		scanf("%s",(x->hoten));
		printf("Nhap diem mon 1:");
		scanf("%f",&(x->d1));
		printf("Nhap diem mon 2:");
		scanf("%f",&(x->d2));
		printf("Nhap diem mon 3:");
		scanf("%f",&(x->d3)); 
	} 
} 

void in(Data x){
	printf("Ten: %s, Ma:%d, Diem1: %.2f, Diem 2:%/2f, Diem 3: %.2f\n", x.hoten,x.masv,x.d1, x.d2,x.d3); 
} 

void processList(LList L){
	Node*pp = L.pHead;
	while(pp!=NULL){
		in(pp->infor);
		pp = pp->next;
	} 
} 

void freeList(LList *L){
	Node*pp = L->pHead;
	while(pp != NULL){
		Node*tmp =pp;
		pp=pp->next;
		free(tmp); 
	} 
	initList(L); 
} 

int main(){
	LList L;
	int kt=0;
	Data x;
	initList(&L);
	do{
		printf("\nChuong trinh lam viec voi DSLK don SV\n");
		printf("\n1: Them nut vao dau danh sach");
		printf("\n2:Them nut vao cuoi danh sach");
		printf("\n3: Them nut vao sau mot nut khac trong danh sach");
		printf("\n4: Tim sinh vien theo ma SV");
		printf("\n9: Duyet ds");
		printf("\n0: Thoat");
		printf("\nMoi ban chon:");
		int chon;
		scanf("%d",&chon);
		switch(chon){
			case 1:
				printf("Nhap so thong tin sv can them\n");
				nhap(&x);
				if(x.masv>0)
					insert_Head(&L,x);
				break;
			case 2:
				printf("Nhap thong tin sv can them\n");
				nhap(&x);
				if(x.masv>0)
					insert_Tail(&L,x);
				break;
			case 3:{
				
				int ma;
				printf("Nhap ma sv cua nut can chen sau:");
				scanf("%d",&ma);
				Node*q = timNode(L,ma);
				if(q==NULL)
					printf("Khong tim thay sv co ma %d\n",ma);
				else{
					printf("Nhap thong tin sv can them\n");
					nhap(&x);
					if(x.masv>0)
						insert_After(&L,q,x); 
				} 
				break;
			}
			case 4:{
				int ma;
				printf("Nhap ma sv can tim: ");
				scanf("%d",&ma);
				Node*q = timNode(L,ma);
				if(q==NULL){
					printf("Khong tim thay sv co ma%d\n", ma); 
				} 
				else{
					printf("Tim thay: ");
					in(q->infor); 
				} 
				break;
			}
			case 9:
				processList(L);
				break;
			case 0:
				printf("Bye bye\n");
				kt =1;
				break;	
			default:
				printf("Lua chon khong hop le\n");	 
		} 
	}while(kt==0);
	
	freeList(&L);
	return 0; 
} 
