# Micro-Servidor HTTP POSIX + Stack DevOps+SRE

Proyecto integrador que une la **programación de sistemas a bajo nivel en C** con prácticas modernas de **DevOps, SysAdmin y Site Reliability Engineering (SRE)**.

El objetivo es demostrar el ciclo de vida completo de una aplicación: desde la implementación de un servidor HTTP mínimo usando únicamente llamadas al sistema POSIX, hasta su empaquetado optimizado, orquestación multi-contenedor, despliegue resiliente en Kubernetes, observabilidad en tiempo real e integración continua.

## Arquitectura y Decisiones Técnicas

* **Programación de Bajo Nivel (`src/server.c`):** Servidor HTTP escrito en C puro utilizando la API de sockets POSIX (`socket`, `bind`, `listen`, `accept`, `write`) sin dependencias externas.

* **Optimización de Contenedores (`Dockerfile`):** Uso de **Multi-stage Builds** y compilación estática (`gcc -static`) para generar un binario independiente de `glibc`, reduciendo el tamaño final de la imagen de >1 GB (entorno de compilación) a **< 10 MB** sobre Alpine Linux.

* **Orquestación Local y Observabilidad (`docker-compose.yml`):** Despliegue coordinado del servidor junto a **cAdvisor**, **Prometheus** y **Grafana** en una red `bridge` aislada con resolución DNS interna y gestión de credenciales mediante archivo `.env`.

* **Alta Disponibilidad en Kubernetes (`k8s/`):** Manifiestos declarativos con 3 réplicas, límites estrictos de CPU/RAM (`requests`/`limits`), sondas de salud (`livenessProbe`) y exposición mediante `NodePort`.

* **CI/CD Automatizado (`.github/workflows/ci-cd.yml`):** Pipeline en GitHub Actions que compila y publica automáticamente la imagen Docker en Docker Hub con cada `push` a la rama `main`.

## Estructura del Repositorio

```
proyecto-final-devops/
├── .github/
│   └── workflows/
│       └── ci-cd.yml          # Pipeline de CI/CD (Build & Push)
├── k8s/
│   ├── deployment.yaml        # 3 réplicas, límites de recursos y livenessProbe
│   └── service.yaml           # Servicio NodePort (puerto 30080)
├── monitoring/
│   └── prometheus.yml         # Configuración de scraping hacia cAdvisor
├── src/
│   └── server.c               # Micro-servidor HTTP en C (POSIX)
├── Dockerfile                 # Multi-stage build (GCC -> Alpine)
├── docker-compose.yml         # Stack completo (App + Observabilidad)
├── .env                       # Plantilla de variables de entorno
└── .gitignore
```

## Inicio Rápido

### Requisitos Previos

* Docker y Docker Compose

* Minikube y `kubectl` (para el despliegue en Kubernetes)

### Opción A: Despliegue con Docker Compose (App + Monitorización)

1. **Clona el repositorio y configura las variables de entorno:**

   ```
   git clone https://github.com/tu_usuario/proyecto-final-devops.git
   cd proyecto-final-devops
   cp .env.example .env
   ```

   *(Edita `.env` con tus credenciales para Grafana: `GRAFANA_USER` y `GRAFANA_PASS`).*

2. **Construye y levanta el stack:**

   ```
   docker compose up -d --build
   ```

3. **Verifica el servidor HTTP:**

   ```
   curl -i http://localhost:8080
   ```

   Salida esperada: `HTTP/1.1 200 OK` — `Servidor C POSIX operativo!`

4. **Accede a la observabilidad:**

   * **Prometheus:** `http://localhost:9090/targets` (verifica que el target `cadvisor` esté `UP`).

   * **Grafana:** `http://localhost:3000`

     1. Añade **Prometheus** como Data Source apuntando a `http://prometheus:9090`.

     2. Importa el dashboard comunitario con ID **`14282`** para visualizar métricas de CPU, RAM y red en tiempo real.

5. **Apagar el entorno:**

   ```
   docker compose down
   ```

### Opción B: Despliegue en Kubernetes (Minikube)

1. **Inicia el clúster local:**

   ```
   minikube start --driver=docker
   
   ```

2. **Construye y carga la imagen local en Minikube:**

   ```
   docker build -t http-posix:latest .
   minikube image load http-posix:latest
   ```

3. **Aplica los manifiestos:**

   ```
   kubectl apply -f k8s/
   ```

4. **Comprueba el estado de los Pods y accede al servicio:**

   ```
   kubectl get pods
   minikube service http-posix-service --url
   ```

   Usa la URL devuelta para probar con `curl -i <URL>`.

5. **Prueba de resiliencia (Auto-healing):**

   ```
   kubectl delete pod <nombre_de_un_pod>
   kubectl get pods
   ```

   Kubernetes detectará la caída y levantará una nueva réplica automáticamente.

6. **Limpieza:**

   ```
   kubectl delete -f k8s/
   ```

## Configuración del Pipeline CI/CD

Para activar la publicación automática en tu propio repositorio de GitHub:

1. Ve a **Settings > Secrets and variables > Actions** en tu repositorio.

2. Crea los siguientes *Repository Secrets*:

   * `DOCKERHUB_USERNAME`: Tu usuario de Docker Hub.

   * `DOCKERHUB_TOKEN`: Un *Access Token* generado desde tu cuenta de Docker Hub.

1. Realiza un `git push` a la rama `main` y verifica la ejecución en la pestaña **Actions**.
