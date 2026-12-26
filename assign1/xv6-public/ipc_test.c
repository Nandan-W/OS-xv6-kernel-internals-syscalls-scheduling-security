#include "types.h"
#include "param.h"
#include "user.h"

void
check(char *name, int ok)
{
	printf(1, "%s: %s\n", ok ? "ok  " : "FAIL", name);
}

int
main(int argc, char *argv[])
{
	int me = getpid();
	int m[2];                 // 2 ints = one 8-byte message
	int i, pid, start, good;

	// mailbox only: send 1 more than cap and so the last oene fails, then read in order 
	good = 1;
	for(i = 0; i < MSSGCOUNT; i++){
		m[0] = i;
		m[1] = i * 10;
		if(send(me, me, m) != 0)
			good = 0;
	}
	check("mailbox takes MSSGCOUNT messages", good);
	check("send to a full mailbox fails", send(me, me, m) == -1);

	good = 1;
	for(i = 0; i < MSSGCOUNT; i++){
		recv(m);
		if(m[0] != i || m[1] != i * 10)
			good = 0;
	}
	check("messages come out in order", good);

	// child calls recv first, so it must block until we send
	pid = fork();
	if(pid == 0){
		start = uptime();
		m[0] = 0;
		recv(m);
		check("child got the right message", m[0] == 1234);
		check("child waited for it", uptime() - start >= 15);
		exit();
	}
	sleep(20);
	m[0] = 1234;
	send(me, pid, m);
	wait();

	// 3. errors
	check("wrong sender pid fails", send(me + 1, me, m) == -1);
	check("missing receiver fails", send(me, 30000, m) == -1);
	pid = fork();
	if(pid == 0)
		exit();
	sleep(10);                // child is now a zombie
	check("send to an exited child fails", send(me, pid, m) == -1);
	wait();

	// 4. killing a process that is blocked in recv must not hang
	pid = fork();
	if(pid == 0){
		recv(m);
		exit();
	}
	sleep(10);
	kill(pid);
	check("blocked receiver can be killed", wait() == pid);

	// 5. many rounds between 2 processes: a lost wakeup would hang here
	pid = fork();
	if(pid == 0){
		for(i = 0; i < 2000; i++){
			recv(m);
			m[0]++;
			send(getpid(), me, m);
		}
		exit();
	}
	m[0] = 0;
	for(i = 0; i < 2000; i++){
		send(me, pid, m);
		recv(m);
	}
	wait();
	check("2000 ping-pong rounds", m[0] == 2000);

	printf(1, "ipc_test finished\n");
	exit();
}
