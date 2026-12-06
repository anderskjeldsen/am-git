/* AROS x86_64 (ABIv11) shim: neither the ABIv11 SDK (SDK-202609) nor any
   other AROS SDK link archive provides stubs for getaddrinfo/freeaddrinfo/
   inet_ntop (netdb.h declares struct addrinfo but not the functions), so the
   plain C symbols that am-net's libc SocketPoll.c references do not resolve
   at link time. Define them here as direct LVO calls into bsdsocket.library
   (SocketBase, opened by the libnet autoinit stub), which the AROS.games
   distro's AROSTCP stack provides at runtime. LVO numbers per
   include/defines/bsdsocket.h. */
#include <proto/exec.h>
#include <proto/bsdsocket.h>
#include <aros/libcall.h>
#include <sys/socket.h>
#include <netdb.h>

#undef getaddrinfo
#undef freeaddrinfo
#undef inet_ntop

int getaddrinfo(const char *node, const char *service,
                const struct addrinfo *hints, struct addrinfo **res)
{
	return AROS_LC4(LONG, RS_getaddrinfo,
		AROS_LCA(const char *, node, A0),
		AROS_LCA(const char *, service, A1),
		AROS_LCA(const struct addrinfo *, hints, A2),
		AROS_LCA(struct addrinfo **, res, A3),
		struct Library *, SocketBase, 136, BSDSocket);
}

void freeaddrinfo(struct addrinfo *ai)
{
	AROS_LC1NR(void, RS_freeaddrinfo,
		AROS_LCA(struct addrinfo *, ai, A0),
		struct Library *, SocketBase, 135, BSDSocket);
}

const char *inet_ntop(int af, const void *src, char *dst, socklen_t len)
{
	return AROS_LC4(STRPTR, RS_inet_ntop,
		AROS_LCA(LONG, af, D0),
		AROS_LCA(void *, src, A0),
		AROS_LCA(char *, dst, A1),
		AROS_LCA(LONG, len, D1),
		struct Library *, SocketBase, 100, BSDSocket);
}

/* arpa/inet.h maps inet_ntop to __inet_ntop at call sites that include it. */
const char *__inet_ntop(int af, const void *src, char *dst, socklen_t len)
{
	return inet_ntop(af, src, dst, len);
}
