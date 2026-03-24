# syntax=docker/dockerfile:1
FROM scratch
#MAINTAINER user@email.com
#LABEL version=1
CMD ["sh"]
# `COPY --chmod=555' doesn't work in Docker 17.12.1-ce.
COPY 2.46p/tools/busybox-minicc-1.21.1.upx /bin/busybox
RUN ["busybox", "sh", "-c", "busybox ln -s busybox /bin/sh && busybox mkdir /tmp && busybox chmod 1777 /tmp"]
WORKDIR /workdir
