# 🌱 Sistema Automatizado para Cultivo Inteligente

### Controle e Monitoramento Ambiental baseado em Arduino UNO

![Arduino](https://img.shields.io/badge/Arduino-UNO-00979D?logo=arduino&logoColor=white)
![Python](https://img.shields.io/badge/Python-3.x-3776AB?logo=python&logoColor=white)
![JavaScript](https://img.shields.io/badge/JavaScript-Google%20Apps%20Script-F7DF1E?logo=javascript&logoColor=black)
![Google Sheets](https://img.shields.io/badge/Google%20Sheets-Integration-34A853?logo=googlesheets&logoColor=white)

## 📌 Sobre o projeto

Este projeto consiste no desenvolvimento de um sistema automatizado para cultivo inteligente em pequena escala, utilizando Arduino UNO para monitoramento das condições ambientais e controle automático de dispositivos.

O sistema realiza a leitura de sensores de umidade do solo, temperatura, umidade do ar e luminosidade. Com base nos valores obtidos, executa o acionamento automático de uma bomba de irrigação e de um ventilador, além de disponibilizar informações em um display LCD.

Os dados coletados são transmitidos por comunicação serial para um programa desenvolvido em Python, que realiza o tratamento das informações e o envio para o Google Apps Script. Posteriormente, os dados são armazenados no Google Sheets, permitindo acompanhar o histórico de monitoramento.

## 🎯 Objetivos

- 🌿 Automatizar o monitoramento das condições ambientais do cultivo.
- 💧 Controlar a irrigação conforme a umidade do solo.
- 🌡️ Realizar o monitoramento da temperatura.
- 💨 Acionar automaticamente o ventilador.
- ☀️ Monitorar as condições de luminosidade.
- 📊 Armazenar os dados para acompanhamento histórico.
- 🔔 Identificar condições ambientais que necessitam de atenção.

## 🛠️ Tecnologias utilizadas

| Tecnologia | Aplicação |
|---|---|
| 🔌 Arduino UNO | Controle e aquisição de dados |
| 💻 C/C++ | Programação do microcontrolador |
| 🐍 Python | Comunicação serial e integração de dados |
| 🌐 JavaScript | Desenvolvimento do Google Apps Script |
| 📊 Google Sheets | Armazenamento dos dados |
| 📡 JSON | Formato de transmissão dos dados |
| 🔗 HTTP POST | Comunicação entre Python e Google Apps Script |

## 🔩 Componentes utilizados

| Componente | Função |
|---|---|
| Arduino UNO | Processamento e controle do sistema |
| Sensor HL-69 | Medição da umidade do solo |
| Sensor DHT11 | Medição da temperatura e umidade do ar |
| Sensor LDR | Monitoramento da luminosidade |
| Bomba de água | Irrigação automática |
| Ventilador | Controle da temperatura |
| Display LCD 16x2 I2C | Exibição das informações |
| Módulo relé | Acionamento dos atuadores |

## 📁 Estrutura do projeto

```text
cultivo-inteligente-arduino/
│
├── 📄 README.md
│
├── 📂 arduino/
│   └── cultivo_inteligente.ino
│
├── 📂 python/
│   └── monitoramento_serial.py
│
└── 📂 google-apps-script/
    └── integracao_google_sheets.js
```

## ⚙️ Funcionamento do sistema

O funcionamento ocorre por meio da integração de três etapas principais:

### 🔌 1. Arduino UNO – C/C++

📄 Arquivo: `cultivo_inteligente.ino`

Responsável pela aquisição de dados dos sensores, processamento das informações e controle dos atuadores.

**Principais funções:**
- Leitura da umidade do solo por meio do sensor HL-69.
- Monitoramento da temperatura e umidade do ar pelo DHT11.
- Medição da luminosidade pelo LDR.
- Acionamento automático da bomba de irrigação.
- Acionamento do ventilador conforme a temperatura.
- Gerenciamento de alertas ambientais.
- Exibição das informações no LCD.
- Transmissão dos dados em formato JSON pela porta serial.

### 🐍 2. Python – Comunicação e integração de dados

📄 Arquivo: `monitoramento_serial.py`

Responsável por receber e tratar as informações transmitidas pelo Arduino e encaminhá-las ao Google Apps Script.

**Principais funções:**
- Estabelecimento da comunicação serial com o Arduino.
- Recepção e interpretação dos dados em formato JSON.
- Separação dos alertas ambientais.
- Verificação de alterações nos valores monitorados.
- Envio dos dados quando ocorre uma mudança significativa ou após o intervalo de gravação de cinco minutos.
- Envio das informações por requisição HTTP POST.

**Bibliotecas utilizadas:**
- `pyserial`
- `json`
- `requests`
- `time`
- `datetime`

### 🌐 3. JavaScript – Google Apps Script

📄 Arquivo: `integracao_google_sheets.js`

Responsável pela recepção e armazenamento das informações enviadas pelo Python.

**Principais funções:**
- Recebimento dos dados por meio de requisições HTTP POST.
- Interpretação do conteúdo JSON.
- Organização das informações em colunas.
- Registro automático dos dados na próxima linha disponível do Google Sheets.
- Retorno de uma mensagem indicando sucesso ou erro na operação.

## 🔄 Fluxo de comunicação

```text
       🌱 SENSORES E ATUADORES
                 |
                 v
        🔌 ARDUINO UNO (C/C++)
                 |
                 | Comunicação serial / JSON
                 v
             🐍 PYTHON
                 |
                 | Requisição HTTP POST
                 v
      🌐 GOOGLE APPS SCRIPT
                 |
                 | Registro dos dados
                 v
         📊 GOOGLE SHEETS
```

## 📊 Organização dos dados

Os dados são armazenados no Google Sheets, na aba denominada `Dados`.

| Coluna | Informação |
|---|---|
| A | 📅 Data |
| B | 🕒 Hora |
| C | 🌡️ Temperatura |
| D | 💧 Umidade do solo |
| E | ☀️ Luminosidade |
| F | 🚰 Estado da bomba |
| G | 💨 Estado do ventilador |
| H | 🔔 Alerta de umidade do solo |
| I | 🌡️ Alerta de temperatura |
| J | ☀️ Alerta de luminosidade |

## 🚀 Configuração e execução

### 🔌 1. Arduino

1. Instalar a Arduino IDE.
2. Instalar as bibliotecas `DHT sensor library` e `LiquidCrystal_I2C`.
3. Conectar o Arduino UNO ao computador.
4. Selecionar a placa e a porta serial corretas.
5. Carregar o arquivo `cultivo_inteligente.ino`.

### 🐍 2. Python

Instalar o Python e as dependências necessárias:

```bash
pip install pyserial requests
```

Configurar no arquivo `monitoramento_serial.py`:

- Porta serial correspondente ao Arduino.
- Velocidade de comunicação de 9600 baud.
- URL do Google Apps Script implantado.

Executar o programa:

```bash
python monitoramento_serial.py
```

### 🌐 3. Google Apps Script

1. Criar uma planilha no Google Sheets.
2. Criar uma aba chamada `Dados`.
3. Abrir o Google Apps Script.
4. Inserir o código de `integracao_google_sheets.js`.
5. Configurar o ID da planilha no código.
6. Implantar o projeto como aplicativo da Web.
7. Configurar a URL de implantação no programa Python.

## 📈 Resultados esperados

- Monitoramento contínuo das condições ambientais.
- Irrigação automatizada conforme a umidade do solo.
- Acionamento automático do ventilador.
- Identificação de condições ambientais inadequadas.
- Registro histórico das informações no Google Sheets.
- Integração entre hardware e diferentes linguagens de programação.

## 🎓 Objetivo acadêmico

Desenvolver uma solução de baixo custo para automação e monitoramento ambiental aplicado ao cultivo de plantas, integrando sensores, atuadores e ferramentas de programação.

O projeto demonstra a aplicação prática de conceitos de automação, instrumentação, programação e integração de tecnologias em uma solução de cultivo inteligente.

## Apoie o projeto
Se este projeto te ajudou, considere me pagar um café ☕: giovannf465@gmail.com

---
<div align="center">

🌱 **Cultivo Inteligente – Automação, Tecnologia e Sustentabilidade**

Desenvolvido com Arduino UNO, Python, JavaScript e Google Sheets.

</div>
