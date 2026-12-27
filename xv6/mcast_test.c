#include "types.h"
#include "param.h"
#include "user.h"

int fails = 0;

void
check(char *name, int ok)
{
	printf(1, "%s: %s\n", ok ? "ok  " : "FAIL", name);
	if(!ok)
		fails++;
}

int
main(int argc, char *argv[])
{
	int me = getpid();
	int pids[MAXREC+1], m[2], i, j, ok, sum;

	// Each child adds its number to every message and sends it back.
	for(i = 0; i < MAXREC; i++){
		pids[i] = fork();
		if(pids[i] == 0){
			for(;;){
				recv(m);
				m[1] += i;
				send(getpid(), me, m);
			}
		}
	}
	pids[MAXREC] = 0;
	sleep(10);

	m[0] = 42; m[1] = 100;
	check("send_multi to 8 blocked receivers", send_multi(me, pids, m) == 0);
	ok = 1; sum = 0;
	for(i = 0; i < MAXREC; i++){
		recv(m);
		if(m[0] != 42)
			ok = 0;
		sum += m[1] - 100;
	}
	check("all 8 got it once", ok && sum == 28);

	// one bad receiver: nobody may get the message
	j = pids[7];
	pids[7] = 30000;
	m[0] = 13;
	check("a dead receiver fails", send_multi(me, pids, m) != 0);
	pids[7] = pids[0];
	check("a repeated receiver fails", send_multi(me, pids, m) != 0);
	pids[7] = me;
	for(i = 0; i < MSSGCOUNT; i++){
		m[0] = 5;
		send(me, me, m);
	}
	m[0] = 13;
	check("a full receiver fails", send_multi(me, pids, m) != 0);
	pids[7] = j;
	sleep(10);
	ok = 1;
	for(i = 0; i < MSSGCOUNT; i++){
		recv(m);
		if(m[0] != 5)
			ok = 0;
	}
	m[0] = 99; m[1] = 0;
	send_multi(me, pids, m);
	for(i = 0; i < MAXREC; i++){
		recv(m);
		if(m[0] != 99)
			ok = 0;
	}
	check("after a failure nobody had received it", ok);

	i = 0;
	check("empty list and wrong sender fail", send_multi(me, &i, m) != 0 && send_multi(me+1000, pids, m) != 0);
	check("bad list pointer fails", send_multi(me, (int*)0x90000000, m) != 0);

	j = pids[2];
	pids[2] = 0;                  // short list
	m[0] = 7; m[1] = 0;
	send_multi(me, pids, m);
	recv(m); sum = m[1];
	recv(m); sum += m[1];
	check("list ends at the first 0", sum == 1);
	for(i = 0; i < 3000; i++){
		m[0] = i; m[1] = 0;
		send_multi(me, pids, m);
		recv(m);
		recv(m);
	}
	check("3000 multicast rounds", m[0] == 2999);

	pids[2] = j;
	for(i = 0; i < MAXREC; i++)
		kill(pids[i]);
	for(i = 0; i < MAXREC; i++)
		wait();
	printf(1, "mcast_test: %s\n", fails ? "SOME TESTS FAILED" : "ALL PASSED");
	exit();
}
