#include <stdlib.h>
#include <stdio.h>
#include <string.h>

struct node {

    char cuvant[30];
    struct node * next;

};

struct node * new_node(char c[]){

    struct node * nou = NULL;
    nou = (struct node *)malloc(sizeof(struct node));

    strcpy(nou -> cuvant, c);
    nou -> next = NULL;

    return nou;
}

struct node * insert(struct node * head, char c[]){

    struct node * ptr = head, * nou = NULL;
    nou = new_node(c);

    if(!head) return nou;

    while(ptr -> next) ptr = ptr -> next;

    ptr -> next = nou;
    return head;

}

struct node * delete_node(struct node * head, char c[]){

    struct node * ptr = head->next, *prev = head;

    if(strcmp(head -> cuvant, c) == 0){
        free(head);
        return ptr;
    }

    while(ptr -> next ){

        if(strcmp( ptr -> cuvant, c) == 0){

            prev -> next = ptr -> next;
            free(ptr);
            return head;

        }
        
        prev = ptr;
        ptr = ptr -> next;

    }

    if(strcmp(ptr -> cuvant, c) == 0){
        prev -> next = NULL;
        free(ptr);
    }

    return head;

}

struct node * anagrame_node(struct node * head, char cuv[]){

    struct node * ptr = head;
    int ok = 0;

    while(ptr){

        int anagrama = check_anagrama(ptr -> cuvant, cuv);
        if(anagrama && strcmp(ptr -> cuvant, cuv) != 0){
            head = delete_node(head,ptr -> cuvant);
            ok = 1;
            ptr = head;
        }

        ptr = ptr->next;
    }

    if(ok) head = delete_node(head, cuv);

    return head;

}


// -----------------CALCULE------------------

int get_indice(char c[], int n){

    int sum = 0;
    for (int i = 0; i<strlen(c); i++){
        sum += c[i];
    }

    return sum % n;
}

int check_anagrama(char cuv1[], char cuv2[]){

     int anagrama = 1;
     char *ch;
        for( int i = 0; i < strlen(cuv1); i++){
            ch = strchr(cuv2, cuv1[i]);
            if (ch == NULL) {
                anagrama = 0;
                break;
            }
        }

    return anagrama;

}

// --------------------DISPLAY--------------

void display(struct node * head, int n){

    struct node * ptr = head;

    while(ptr){
        int indice = get_indice(ptr -> cuvant, n);
        printf("%s %d\n", ptr -> cuvant, indice);

        ptr = ptr -> next;
    }

}

void display_case2(struct node * head, char c[]){

    struct node * ptr = head;

    while(ptr){ 

        int  anagrama = check_anagrama(c,ptr -> cuvant);
        if(anagrama) printf("%s\n", ptr -> cuvant);

        ptr = ptr -> next;

    }


}

void display_case3(struct node * head, int n){

    struct node * ptr = head;

    while(ptr){
        int indice = get_indice(ptr -> cuvant, n);
        printf("%s\n", ptr -> cuvant);

        ptr = ptr -> next;
    }

}





int main(){

    char cuv[30];
    int n,nr_cuvinte,comanda;
    
    printf("Input: ");
    scanf("%d%d", &n, &nr_cuvinte);

    struct node * hashmap[n];

    for (int i =0; i<n ;i++){
        hashmap[i] = NULL;
    }

    for(int i =0; i< nr_cuvinte; i++){

        scanf("%s", cuv);
        int index = get_indice(cuv , n);
        
        hashmap[index] = insert(hashmap[index], cuv); 

       // printf("%s\n", cuv);

    }

    scanf("%d", &comanda);

    switch (comanda)
    {
    case 1:{
        
        for(int i = 0; i < n; i++)
            display(hashmap[i], n);

        break;
    }

    case 2:{

        scanf("%s", cuv);

        display_case2(hashmap[get_indice(cuv , n)] , cuv);

        break;
    }

    case 3:{

        for ( int i = 0; i < n; i++){

            struct node * current = hashmap[i];
            while(current){

                hashmap[i] = anagrame_node(hashmap[i], current -> cuvant);

                current = current -> next;
            }

        }

        for ( int i = 0 ; i < n ; i++){
            display_case3(hashmap[i],n);
        }

        break;
    }
    
    default:
        break;
    }




}

