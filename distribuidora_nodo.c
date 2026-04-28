#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>   

typedef struct Tarea{ 
int TareaID;//Numérico autoincremental comenzando en 1000 
char *Descripcion;  //       
int Duracion; // entre 10 – 100  
} Tarea;  

typedef struct Nodo{ 
Tarea T;  
struct Nodo *Siguiente;  
} Nodo; 




Nodo * crearListaVacia() 
    {
        return NULL;
    }
Nodo * crearNodo(int id,char * descrip, int dur)
    {       
        
        Nodo * TPendiente = (Nodo *) malloc(sizeof(Nodo));
        TPendiente->T.TareaID = id;
        TPendiente->T.Duracion = dur;
        TPendiente->T.Descripcion = (char  *) malloc((strlen(descrip) + 1) * sizeof(char));
        strcpy(TPendiente->T.Descripcion,descrip);
        TPendiente->Siguiente = NULL;
        return TPendiente;
    }
void insertarTarea(Nodo **Start, Nodo * nuevoNodo)
    {   
        nuevoNodo->Siguiente= *Start;
        * Start  = nuevoNodo;
    }
int main(){
    srand(time(NULL));

    int idActual = 1000;
    char buff[100];
    int dur;
    char respuesta;
    
do{  
    printf("Ingrese descripcion de la tarea: \n");
    fgets(buff,sizeof(buff),stdin);
    printf("ingrese la duracion de la tarea: \n");
    scanf("%i", &dur);

    Nodo * start;
    start = crearListaVacia();
    Nodo * N = crearNodo(idActual,buff,dur);

    insertarTarea(&start, N );
    
    idActual++;

    printf("Quiere cargar otra tarea?\n");
    fgets(respuesta,sizeof(respuesta),stdin);
}while(respuesta == "si");

  return 0;  
}