# --- ETAPA 1: Compilación ---
FROM gcc:13 AS builder
WORKDIR /build

COPY src/server.c .
RUN gcc -Wall -Wextra -Werror -static server.c -o http_server

# --- ETAPA 2: Producción ---
FROM alpine:latest
WORKDIR /app

COPY --from=builder /build/http_server .

EXPOSE 8080
ENTRYPOINT ["./http_server"]
