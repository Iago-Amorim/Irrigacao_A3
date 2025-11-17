# 💧 Sistema de Irrigação Automático com ESP32

Este projeto implementa um **sistema de irrigação inteligente** utilizando o **ESP32**, um **sensor de umidade EF-48**, e uma **ponte H** para controlar uma bomba d’água.
O sistema cria uma **rede Wi-Fi própria**, hospeda uma **interface web moderna**, exibe a **umidade do solo em tempo real** e permite **ligar/desligar a bomba manualmente**.

---

## 🚀 Funcionalidades

* 📡 **Cria um Access Point Wi-Fi** (rede própria)
* 🌐 **Servidor Web com interface responsiva**
* 🌱 **Leitura da umidade do solo (0% a 100%)**
* 🤖 **Controle automático da bomba** baseado na umidade:

  * Liga abaixo de **40%**
  * Desliga acima de **70%**
* 🖐️ **Controle manual** via página HTML
* 📊 **Barra de progresso animada** mostrando a umidade
* 🔌 Controle da bomba via **ponte H (IN1 e IN2)**
* 🔄 Atualização automática a cada 2 segundos

---

## 🛠️ Hardware Necessário

* ESP32
* Sensor de umidade EF-48
* Ponte H (L298N ou similar)
* Mini bomba d’água (3V–6V)
* Jumpers / Protoboard
* Fonte adequada

---

## 🔌 Ligações

| Componente             | Pino do ESP32       |
| ---------------------- | ------------------- |
| Sensor EF-48           | GPIO 33 (analógico) |
| Ponte H – IN1          | GPIO 16             |
| Ponte H – IN2          | GPIO 17             |
| Bomba → Saída da ponte | —                   |

---

## 📶 Configuração Wi-Fi (Access Point)

A placa cria um Wi-Fi próprio:

```
SSID: projeto_irrigacao
SENHA: 12345A3
```

Após conectar, acesse:

```
http://192.168.4.1
```

---

## 🖥️ Interface Web

A página exibe:

* Umidade do solo
* Barra animada
* Botão para ligar/desligar a bomba manualmente

### 📸 Exemplo da Interface

![Interface Web](img/imagem_1.png)

A interface foi construída com HTML, CSS e JavaScript nativos, carregados diretamente do ESP32.

---

## 🧠 Lógica de Funcionamento

### 🔹 Modo Automático

Ativado quando o botão manual **não está ligado**.

* **< 40%** → Liga a bomba
* **> 70%** → Desliga a bomba

### 🔹 Modo Manual

➤ O botão na página força o ligar/desligar da bomba.

---

## 📁 Código Completo

O código inclui:

* Setup de Wi-Fi AP
* AsyncWebServer
* Página HTML embutida
* Leituras do sensor (mapeadas de 1200–3500 para 0–100%)
* Lógica automática
* Rotas `/`, `/dados`, `/toggle`

---

## ▶️ Como Executar

1. Instale as bibliotecas:

   * **ESPAsyncWebServer**
   * **AsyncTCP**

2. Carregue o código no ESP32 usando o Arduino IDE.

3. Conecte-se à rede **projeto_irrigacao**.

4. Acesse **[http://192.168.4.1](http://192.168.4.1)** para controlar o sistema.

---

## 📝 Notas

* Os valores do sensor (seco = 3500, molhado = 1200) podem variar conforme o solo.
  Ajuste se necessário.
* A bomba só liga se o sensor indicar realmente baixa umidade.
* O modo manual sempre tem prioridade.

---

## 👥 Integrantes do Projeto — UNIFACS

**Alunos:**

* Iago Assunção Amorim
* João Henrique Araujo Carneiro da Cunha
* Júlia Moreira Silva dos Santos
* Marcos Caique Campelo de Miranda
* Maria Eduarda Santos da Silva

**Professor:**

* Euclerio Barbosa Ornellas Filho
* Cristiano Osinski

---

## 📜 Licença

Este projeto é livre para estudo e uso pessoal.
Contribuições são bem-vindas! 😊