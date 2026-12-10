# Plano de adaptação nativa para PS3

## Objetivo
Transformar o Football Simulator 2027, atualmente em HTML/JavaScript, em um aplicativo nativo executável no PS3 com HEN.

## Fase 1 — entender o jogo atual
1. Preservar `Football_Simulator_2027_v41.html` sem alterações.
2. Mapear telas, menus, campeonatos, clubes, escalações e configurações.
3. Identificar as regras da simulação: calendário, resultados, classificação, artilharia e assistências.
4. Identificar como os dados são salvos no navegador (por exemplo, localStorage).

## Fase 2 — definir a versão inicial do PS3
A primeira versão deve priorizar:
- menu principal;
- navegação pelo controle do PS3;
- seleção de campeonato;
- clubes e tabela;
- simulação de partidas;
- salvamento local.

Recursos mais complexos podem entrar depois.

## Fase 3 — reimplementar
1. Criar a interface nativa.
2. Reimplementar as estruturas de clubes, jogadores e competições.
3. Reimplementar o motor de partidas e a atualização da tabela.
4. Reimplementar artilharia, assistências e estatísticas.
5. Criar salvamento e carregamento.

## Fase 4 — compilar e testar
1. Configurar um ambiente PS3 homebrew compatível (PSL1GHT/PS3DEV).
2. Compilar o código para gerar um executável ELF de PS3.
3. Testar no emulador ou console compatível.
4. Corrigir erros de controle, vídeo, memória e salvamento.

## Fase 5 — empacotar
Somente depois de existir um ELF funcional:
1. Preparar os metadados e arquivos exigidos pelo pacote.
2. Gerar o PKG.
3. Testar a instalação no PS3 com HEN.

## Estado atual
- [ ] Analisar todas as telas e regras do HTML.
- [ ] Definir a primeira versão jogável.
- [ ] Implementar interface nativa.
- [ ] Implementar simulação e campeonatos.
- [ ] Implementar salvamento.
- [ ] Compilar ELF.
- [ ] Gerar e testar PKG.

**Aviso:** este plano não afirma que o jogo já foi convertido. Ainda não existe um ELF ou PKG neste pacote.
