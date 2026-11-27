# Sistema de Controle de Senhas e Filas de Atendimento

Este projeto consiste em um software desenvolvido em **Linguagem C** para automação de triagem, emissão e gerenciamento de filas de atendimento em clínicas ou estabelecimentos de saúde, baseado em critérios estritos de prioridade e precedência.

## 📋 Módulos Implementados

- **Módulo 1 — Registro de senhas:** Coleta dados demográficos e clínicos (`gênero`, `idade`, `gestante`, `lactante`, `necessidade especial`, `obesidade`) e gera automaticamente a senha de acordo com a regra de negócio.
- **Módulo 2 — Classificação das senhas:** Categoriza os pacientes em três faixas independentes e sequenciais:
  - **Urgente (`U`)**: Pacientes com idade superior a 80 anos (`U001`, `U002`...).
  - **Preferencial (`P`)**: Gestantes, lactantes, pessoas com necessidades especiais, obesas, mulheres com 60 anos ou mais e homens com 65 anos ou mais (`P001`, `P002`...).
  - **Normal (`N`)**: Demais casos sem prioridade (`N001`, `N002`...).
- **Módulo 3 — Registro de atendimento:** Permite consultar a próxima senha por ordem de prioridade (`Urgente` > `Preferencial` > `Normal`), disparar chamadas individuais, identificar o paciente atual e finalizar atendimentos.
- **Módulo 4 — Painel de chamada:** Interface textual atualizada em tempo real contendo o status do atendimento atual e contadores de espera separados por categoria.

## 🚀 Como Compilar e Executar

Certifique-se de ter um compilador C instalado (como o `gcc`). No terminal, execute os seguintes comandos:

```bash
# Compilar o código fonte
gcc sistema_senhas.c -o sistema_senhas

# Executar o programa
./sistema_senhas
```

## 📊 Exemplo Demonstrativo de Execução

1. **Cadastro de Paciente 1:** Idade `85`, Gênero `M` -> Classificado como **Urgente** (`U001`).
2. **Cadastro de Paciente 2:** Idade `28`, Gênero `F`, Gestante `1` -> Classificado como **Preferencial** (`P001`).
3. **Cadastro de Paciente 3:** Idade `30`, Gênero `M` -> Classificado como **Normal** (`N001`).
4. **Chamada de Atendimento:** O sistema dará precedência automática para a senha **`U001`**, independentemente da ordem de chegada.
