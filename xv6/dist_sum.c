#include "types.h"
#include "user.h"

int arr[1000];

int main(int argc, char * argv[]){
    int coordinator = getpid(),child_id;

    int id=0,sum=0,plain_sum = 0, i, mssg_arr[2];

    int fd;
    int n,k;
    int calculation_type;
    char buf[512];

    if( argc !=3 ){
        printf(1,"expected 2 params..... found invalid count of params...exiting......\n");
        exit();
    }
    calculation_type = atoi(argv[1]); // 0 to find sum, 1 for variance

    fd = open(argv[2],0); // 0 = read only
    if( fd < 0 ){
        printf(1,"error opening input file... exiting......\n");
        exit();
    }

    n=0;
    while((k = read(fd,buf,sizeof(buf))) > 0 ){
        for(i=0;i<k;i++){
            if(buf[i] == '\n' || buf[i] == '\t' || buf[i] == ' ' || buf[i] == '\r')
                continue;
            if( buf[i] >= '0' && buf[i] <= '9' && n < 1000 ){
                arr[n++] = buf[i] - '0';
            }
            else{
                if( n < 1000 ){
                    printf(1,"invalid input numbers.... need every single number to be between 0 and 9\n");
                    exit();
                }
                printf(1,"more than 1000 numbers present..... reading only first 1000\n");
                break;
            }
        }
        if( n >= 1000 )
            break;
    }
    close(fd);

    if(n < 1000){
        printf(1, "need 1000 numbers, found %d\n", n);
        exit();
    }

    for(i=0;i<1000;i++){
        plain_sum += arr[i];
    }
    printf(1,"plain sum without distributed programming is :: %d\n", plain_sum);

    for(i=0;i<7;i++){
        child_id = fork();
        if( child_id == 0 ){
            id = i+1;
            break;
        }
    }

    for(i=0;i<125;i++){
        sum += arr[id*125 + i];
    }
    mssg_arr[0] = sum;
    if(id != 0 ){
        send(getpid(),coordinator,mssg_arr);
    }
    else{
        for(i=0;i<7;i++){
            recv(mssg_arr);
            sum += mssg_arr[0];
        }
        printf(1,"sum of 1000 integers in file %s is %d\n", argv[2], sum);
        for(i=0;i<7;i++)
            wait();
    }

    // return 0;
    exit();
}