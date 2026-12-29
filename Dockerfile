FROM python:3.11-slim

# Install gcc (to compile kavach_core.c -> libkavach_core.so) and libsndfile1 (for soundfile)
RUN apt-get update && apt-get install -y --no-install-recommends \
    gcc libc6-dev libsndfile1 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy requirements first for fast Docker caching
COPY requirements.txt /app/requirements.txt
RUN pip install --no-cache-dir -r /app/requirements.txt

# Copy KAVACH-ZERO V1.0 core files
COPY kavach_core.c /app/kavach_core.c
COPY main.py /app/main.py
COPY index.html /app/index.html

# Compile Native C Security Kernel (strict 0-warning build)
RUN gcc -O2 -Wall -Wextra -Werror -shared -fPIC /app/kavach_core.c -lm -o /app/libkavach_core.so

ENV PORT=8000
EXPOSE 8000

CMD ["sh", "-c", "uvicorn main:app --host 0.0.0.0 --port ${PORT:-8000}"]
