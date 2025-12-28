FROM ubuntu:22.04

RUN apt-get update && apt-get install -y build-essential wget curl openssh-server python3 default-mysql-client libmysqlclient-dev vim
RUN ln -s /usr/bin/python3 /usr/bin/python


WORKDIR /tmp/build

RUN mkdir -p sqlrelay rudiments /var/log/sqlrelay/debug/

COPY sqlrelay/ sqlrelay/ 
COPY rudiments/ rudiments/

RUN cd rudiments \
    && ./configure --prefix=/usr/local/ \
    && make -j$(nproc) \
    && make install \
    && ldconfig

RUN cd sqlrelay \ 
    && ./configure --prefix=/usr/local/ --with-rudiments-prefix=/usr/local/rudiments --with-mysql-prefix=/usr > conf.txt \
    && make \
    && make install \
    && ldconfig

RUN mkdir /etc/sqlrelay

RUN useradd -m ken && \
    echo "ken:123" | chpasswd && \
    echo "root:123" | chpasswd && \
    sed -i 's/#PermitRootLogin prohibit-password/PermitRootLogin yes/' /etc/ssh/sshd_config

RUN mkdir /var/run/sshd
EXPOSE 22

WORKDIR /etc/sqlrelay
#CMD ["sqlr-start", "-config", "/etc/sqlrelay/sqlrelay.conf", "-id", "example", "-fore"]
