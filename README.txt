
# FarmTech Solutions – Fase 2: Iniciando a coleta de Dado (ESP32 + Wokwi + Python + R)

Projeto completo para executar no **VS Code (Mac)** com **PlatformIO** e simular no **Wokwi**:
- 3 botões (N, P, K) → NPK
- LDR → pH (mapa 0–14)
- DHT22 → umidade do solo (proxy)
- Relé → bomba d’água
- Lógica configurável (Goji Berry)
- Python (OpenWeather) para prob. de chuva (cole `RAIN=x.xx` no Serial)
- R (opcional) para sugerir metas e recomendação (cole `TARGETHUM/PHMIN/PHMAX` no Serial)

Link Video YouTube 

https://youtu.be/KYIF-b9TrQI


## Estrutura
```
platformio.ini
wokwi.toml
diagram.json
src/
  main.cpp
  config.h
include/
  utils.h
python/
  weather_fetch.py
r/
  irrigacao_decisao.R
data/
  sensor_samples.csv
```

## Como rodar (VS Code + PlatformIO)
1. Abra a pasta no VS Code (confirme que `platformio.ini` está na **raiz**).
2. Instale/extensão **PlatformIO IDE** e **confie** na pasta (Trust). 
3. **Build** (PlatformIO: Build). O PIO baixa libs/toolchain na 1ª vez.
4. **Start Simulation** (Wokwi). 
5. Abra o **Serial Monitor** (115200).
6. Rode o Python:
   ```bash
   cd python
   python3 weather_fetch.py --city "Barueri,BR" --api SUA_API_KEY
   ```
   Copie a saída (ex.: `RAIN=0.65`) e **cole** no Serial Monitor do ESP32.
7. (Opcional) Rode o R:
   ```bash
   cd r
   Rscript irrigacao_decisao.R
   ```
   Copie as sugestões `TARGETHUM=..`, `PHMIN=..`, `PHMAX=..` e **cole** no Serial.

## Comandos Serial aceitos
```
RAIN=0.60
TARGETHUM=45
PHMIN=6.0
PHMAX=7.2
STATUS?
```

## Pinout
- DHT22 → GPIO 27
- LDR (ADC) → GPIO 34
- Relé (IN) → GPIO 23
- Botões N/P/K → GPIO 14/12/13 (INPUT_PULLUP)



# Análise opcional em R — define metas e recomendação

## Observações
- No Wokwi, use os sliders (umidade/luz) e pressione os botões.
- A irrigação **liga** se: `umidade < alvo` **e** `pH` dentro da faixa **e** `RAIN < 0.5`.
- Alvos ajustáveis em `src/config.h` ou via Serial.


