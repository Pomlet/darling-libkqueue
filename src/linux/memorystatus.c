/*
 * Darwin's EVFILT_MEMORYSTATUS reports memory pressure. Linux has
 * no equivalent event here, so knotes are accepted and never fire, like a
 * machine that never runs short of memory. Without the filter, every
 * libdispatch process logs a kevent bug at start when it installs its
 * memory pressure source.
 */

#include "private.h"

static int
evfilt_memorystatus_copyout(struct kevent64_s *dst, struct knote *src, void *ptr)
{
    return (-1);
}

static int
evfilt_memorystatus_knote_create(struct filter *filt, struct knote *kn)
{
    return (0);
}

static int
evfilt_memorystatus_knote_modify(struct filter *filt, struct knote *kn,
        const struct kevent64_s *kev)
{
    return (0);
}

static int
evfilt_memorystatus_knote_noop(struct filter *filt, struct knote *kn)
{
    return (0);
}

const struct filter evfilt_memorystatus = {
    EVFILT_MEMORYSTATUS,
    NULL,
    NULL,
    evfilt_memorystatus_copyout,
    evfilt_memorystatus_knote_create,
    evfilt_memorystatus_knote_modify,
    evfilt_memorystatus_knote_noop,
    evfilt_memorystatus_knote_noop,
    evfilt_memorystatus_knote_noop,
};
