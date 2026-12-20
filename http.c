#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h>

int main(void){

    int socky = socket(AF_INET, SOCK_STREAM,IPPROTO_TCP);


    struct sockaddr_in socket_address = {0};
    socket_address.sin_family = AF_INET;
    socket_address.sin_port = htons(8080); //puerto estandar de http
    socket_address.sin_addr.s_addr = INADDR_ANY; 

  
    int bindeo = bind(socky,(struct sockaddr *) &socket_address, sizeof(socket_address)); //casteo a sockaddr*, nada raro solo es el tipo que recibe la funcion (pide sockaddr, le paso sockaddr_in)
    printf("Esperando conexion...\n");
    listen(socky, 3); //a lo sumo 3 clientes en la cola 

    
    int cliente_socky = accept(socky,NULL,NULL);
    printf("Conexion hecha\n");

    char buffer[1024];
    ssize_t  respuesta = recv(cliente_socky, buffer, sizeof(buffer)-1, 0);

    if(respuesta > 0){
        buffer[respuesta] = '\0';
        printf("Cliente: %s\n", buffer);
    }

    char mensaje_a_cliente[] = "Hola cliente";
    send(cliente_socky, mensaje_a_cliente, strlen(mensaje_a_cliente),0); //esto puede enviar menos bytes de los necesarios, ver

    printf("Conexion terminada\n");

    close(cliente_socky);
    close(socky);

    

    return 0;
}
