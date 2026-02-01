/* posix_sig.c - POSIX Signal Handling Extensions
 * Unix V6 x86 Port - Advanced Signal Support
 */

#include "include/param.h"
#include "include/types.h"
#include "include/systm.h"
#include "include/user.h"
#include "include/proc.h"

/* External declarations */
extern void psignal(struct proc *p, int sig);

/* Signal set operations */

/*
 * sigemptyset - Initialize signal set to empty
 */
int sys_sigemptyset(void) {
    unsigned long *set = (unsigned long *)u.u_arg[0];
    
    set[0] = 0;
    set[1] = 0;
    return 0;
}

/*
 * sigfillset - Initialize signal set to full
 */
int sys_sigfillset(void) {
    unsigned long *set = (unsigned long *)u.u_arg[0];
    
    set[0] = 0xFFFFFFFF;
    set[1] = 0xFFFFFFFF;
    return 0;
}

/*
 * sigaddset - Add signal to set
 */
int sys_sigaddset(void) {
    unsigned long *set = (unsigned long *)u.u_arg[0];
    int signo = u.u_arg[1];
    
    if (signo < 1 || signo > 63) {
        u.u_error = EINVAL;
        return -1;
    }
    
    if (signo < 32)
        set[0] |= (1 << signo);
    else
        set[1] |= (1 << (signo - 32));
        
    return 0;
}

/*
 * sigdelset - Remove signal from set
 */
int sys_sigdelset(void) {
    unsigned long *set = (unsigned long *)u.u_arg[0];
    int signo = u.u_arg[1];
    
    if (signo < 1 || signo > 63) {
        u.u_error = EINVAL;
        return -1;
    }
    
    if (signo < 32)
        set[0] &= ~(1 << signo);
    else
        set[1] &= ~(1 << (signo - 32));
        
    return 0;
}

/*
 * sigismember - Test if signal is in set
 */
int sys_sigismember(void) {
    unsigned long *set = (unsigned long *)u.u_arg[0];
    int signo = u.u_arg[1];
    
    if (signo < 1 || signo > 63) {
        u.u_error = EINVAL;
        return -1;
    }
    
    if (signo < 32)
        u.u_rval = (set[0] & (1 << signo)) ? 1 : 0;
    else
        u.u_rval = (set[1] & (1 << (signo - 32))) ? 1 : 0;
        
    return 0;
}

/*
 * sigaction - Set signal action
 */
int sys_sigaction(void) {
    int sig;
    struct {
        void (*handler)(int);
        unsigned long mask[2];
        int flags;
    } *act, *oldact;
    
    sig = u.u_arg[0];
    act = (void *)u.u_arg[1];
    oldact = (void *)u.u_arg[2];
    
    /* Validate signal number */
    if (sig < 1 || sig >= NSIG || sig == 9 || sig == 19) {  /* Can't catch SIGKILL, SIGSTOP */
        u.u_error = EINVAL;
        return -1;
    }
    
    /* Return old action if requested */
    if (oldact != NULL) {
        oldact->handler = (void (*)(int))u.u_signal[sig];
        oldact->mask[0] = 0;  /* Not implemented yet */
        oldact->mask[1] = 0;
        oldact->flags = 0;
    }
    
    /* Set new action if provided */
    if (act != NULL) {
        u.u_signal[sig] = (int)act->handler;
        /* TODO: Store mask and flags */
    }
    
    return 0;
}

/*
 * sigprocmask - Examine and change blocked signals
 */
int sys_sigprocmask(void) {
    int how;
    unsigned long *set;
    unsigned long *oldset;
    struct proc *p = u.u_procp;
    
    how = u.u_arg[0];
    set = (unsigned long *)u.u_arg[1];
    oldset = (unsigned long *)u.u_arg[2];
    
    /* Return old mask if requested */
    if (oldset != NULL) {
        *oldset = u.u_sigmask;
    }
    
    /* Set new mask if provided */
    if (set != NULL) {
        switch (how) {
        case 0:  /* SIG_BLOCK - add to mask */
            u.u_sigmask |= *set;
            break;
            
        case 1:  /* SIG_UNBLOCK - remove from mask */
            u.u_sigmask &= ~(*set);
            break;
            
        case 2:  /* SIG_SETMASK - replace mask */
            u.u_sigmask = *set;
            break;
            
        default:
            u.u_error = EINVAL;
            return -1;
        }
    }
    
    return 0;
}

/*
 * sigpending - Get pending signals
 */
int sys_sigpending(void) {
    unsigned long *set = (unsigned long *)u.u_arg[0];
    
    /* Return pending signals that are blocked */
    *set = u.u_pendingsig;
    return 0;
}

/*
 * sigsuspend - Wait for signal with temporary mask
 */
int sys_sigsuspend(void) {
    unsigned long *mask = (unsigned long *)u.u_arg[0];
    uint32_t oldmask;
    
    /* Save current mask */
    oldmask = u.u_sigmask;
    
    /* Set temporary mask */
    u.u_sigmask = (uint32_t)*mask;
    
    /* Wait for signal */
    for (;;) {
        sleep((caddr_t)&u, PSLEP);
        /* Will be awakened by signal delivery */
        if (u.u_procp->p_sig)
            break;
    }
    
    /* Restore old mask */
    u.u_sigmask = oldmask;
    
    u.u_error = EINTR;
    return -1;
}

/*
 * raise - Send signal to self
 */
int sys_raise(void) {
    int sig = u.u_arg[0];
    
    /* Send signal to current process */
    psignal(u.u_procp, sig);
    return 0;
}
