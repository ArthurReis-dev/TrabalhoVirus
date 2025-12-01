# 🧮 Calculadora C++ com GTK e GStreamer

Este projeto combina uma **calculadora em C++** com operações matemáticas e de bits, junto com uma integração gráfica usando **GTK** e reprodução de áudio via **GStreamer**.  
Após cada operação, uma janela popup é exibida com uma imagem (`cratos.png`) e um som (`som.mp3`) é reproduzido.

---

## 🚨 Aviso Importante

⚠️ **Este projeto é apenas um trabalho de faculdade com fins educacionais, voltado para aprendizado sobre conceitos de vírus e comportamento de programas potencialmente indesejados.**  
Não é destinado para uso em produção ou em computadores pessoais.  

👉 Caso queira executar, recomenda-se **rodar em uma máquina virtual** para evitar qualquer risco de travamento ou danos ao seu sistema principal.

---

## 🚀 Funcionalidades

- **Operações matemáticas básicas:**
  - Soma (+)
  - Subtração (-)
  - Multiplicação (*)
  - Divisão (/)

- **Operações de bit:**
  - AND (&)
  - OR (|)
  - XOR (^)
  - NOT (~)

- **Integração multimídia:**
  - Exibição de imagem em popup (via GTK)
  - Reprodução de áudio (via GStreamer)

---

## 📂 Estrutura esperada

Na mesma pasta do executável devem estar:
- `som.mp3` → arquivo de áudio que será reproduzido
- `cratos.png` → imagem exibida nos popups

---

## 🛠️ Dependências

Certifique-se de ter instalados:

- **GTK** (>= 3.0)
- **GStreamer**
- Compilador C++ (g++, clang, etc.)

No Ubuntu/Debian, por exemplo:
```bash
sudo apt-get install build-essential libgtk-3-dev libgstreamer1.0-dev libgstreamer-plugins-base1.0-dev
