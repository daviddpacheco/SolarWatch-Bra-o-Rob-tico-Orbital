# 🤖 SolarWatch — Braço Robótico Orbital

**FIAP · Global Solution 2026 · Engenharia de Software · 4º Ano · Presencial** **Disciplina:** Project-Based Maker Lab (PBML)

---

## 👥 Integrantes

| Nome                               |   RM   |
|----------------------------------  |--------|
| Orlando Akio Morii Cardoso         | 98067  |
| Pedro Henrique Alves Guariente     | 550301 |
| David de Medeiros Pacheco Junior   | 551462 |
| Kaique Maia Reis Silva             | 552112 |

---

## 📌 Sobre o Projeto

O **SolarWatch Braço Orbital** é o componente físico/embarcado da solução SolarWatch — plataforma de BI para monitoramento e previsão de eventos solares críticos.

O braço robótico simula um sistema de **Docking & Retrieval** em ambiente de microgravidade: coleta amostras ou posiciona sensores em uma estação espacial de monitoramento solar. O LED de status indica quando o braço está em operação ativa, integrando visualmente o conceito de alerta da plataforma principal.

**Conexão com ODS 9** — Inovação em infraestrutura espacial para monitoramento de fenômenos solares.

---

## 🔗 Acesso ao Simulador

>👉 [Abrir projeto no Wokwi/Tinkercad] https://wokwi.com/projects/465915352425029633

---

## 🛠️ Hardware Utilizado

| Componente | Quantidade | Pino Arduino |
|---|---|---|
| Arduino Uno | 1 | — |
| Servomotor SG90 (9g) — Articulação do braço | 1 | Pino 9 |
| Servomotor SG90 (9g) — Garra | 1 | Pino 10 |
| LED vermelho (status) | 1 | Pino 13 |
| Resistor 220Ω | 1 | Em série com LED |
| Fonte de bancada | 1 | 5V ou 6V |

---

## ⚙️ Como Operar o Braço

### 1. Abrir o Monitor Serial
No Wokwi (ou Tinkercad/Arduino IDE):
- Clique no ícone do **Monitor Serial** (canto inferior da tela)
- Confirme que a velocidade está em **9600 baud**
- Inicie a simulação clicando em ▶️ **Start Simulation**

### 2. Comandos disponíveis

| Comando | Ação | Ângulo |
|---------|------|--------|
| `U` | Move o **braço para CIMA** | 0° → 90° |
| `D` | Move o **braço para BAIXO** | 90° → 0° |
| `O` | **Abre** a garra | 0° → 90° |
| `C` | **Fecha** a garra | 90° → 0° |
| `S` | Exibe **status atual** dos servos | — |

### 3. Exemplo de sequência de coleta de amostra
```text
U   → Posiciona braço em ângulo de alcance
O   → Abre garra para captura
C   → Fecha garra sobre a amostra
D   → Retorna braço à posição base
S   → Confirma status final