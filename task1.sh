#!/bin/bash

if [ -z "$1" ]; then
    echo "Błąd: Brak argumentu czasu."
    exit 1
fi

trap_ctrl_c() {
    echo -e "\n[Nadzorca] Wykryto sygnał przerwania (Ctrl+C)."
    kill $PID 2>/dev/null
    echo "[Nadzorca] Zadanie (PID: $PID) zostało przerwane."
    echo "Zakończono z błędem."
    exit 1
}

trap 'trap_ctrl_c' SIGINT

sleep $1 &
PID=$!

echo "[Nadzorca] Rozpoczęto monitorowanie zadania PID: $PID."

wait $PID

if [ $? -eq 0 ]; then
    echo "[Nadzorca] Zadanie zakończone sukcesem."
    echo "Raport: Sukces."
fi
