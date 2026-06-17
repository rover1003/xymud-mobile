FROM fluffos/fluffos:latest
WORKDIR /mud
COPY . /mud
EXPOSE 5555 6666 8888
ENTRYPOINT ["/fluffos/bin/driver"]
CMD ["/mud/config.ini"]
