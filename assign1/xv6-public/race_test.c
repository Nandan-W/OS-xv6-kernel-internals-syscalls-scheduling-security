#include "types.h"
#include "user.h"

int
main(int argc, char *argv[])
{
	int i, j;

	toggle();                 

	for(i = 0; i < 4; i++){
		if(fork() == 0){
			for(j = 0; j < 10000; j++)
				getpid();
			exit();
		}
	}
	for(i = 0; i < 4; i++)
		wait();

	toggle();                 // OFF, so the counts stay fixed
	printf(1, "expected sys_getpid 40000\n");
	print_count();
	exit();
}