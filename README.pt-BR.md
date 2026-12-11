# ETS2 & ATS Truck Dirt

[English](README.md) | [Desenvolvedores](README-dev.md) | **Português (Brasil)**

Pegue uma estrada de terra e veja a poeira subir das rodas para a cabine. No **Truck Dirt**, caminhão, carreta e carga acumulam poeira, lama e sujeira de estrada conforme o piso e o clima. No fim da viagem, pare num posto e lave o conjunto com **Ctrl+Shift+F9**.

**Compatibilidade:** Euro Truck Simulator 2 **1.62** e American Truck Simulator **1.62** testados em modo individual, no Windows 10/11 de 64 bits com DirectX 11.

**[Baixar Truck Dirt (ZIP)](https://github.com/Rhaiderr/ets2-truck-dirt/releases/latest/download/ets2-truck-dirt.zip)** · [Todas as versões](https://github.com/Rhaiderr/ets2-truck-dirt/releases) · [Instalação](#instalação) · [Mod Hub](https://rhaiderr.github.io/mod-hub/#truck-dirt)

![Um Volvo VNL com a frente suja de estrada puxando uma prancha com uma pá carregadeira JCB limpa](docs/img/readme/2026-10-31-ats-vnl2025-frente-suja-carga-limpa.jpg)

*No American Truck Simulator, o Volvo VNL já está coberto de poeira. A pá carregadeira acabou de ser embarcada e ainda está limpa.*

## O que ele faz

- **Sujeira conforme o chão e o clima.** O jogo diz em que cada roda está rodando (asfalto, terra, brita, grama, neve). Terra seca levanta **poeira**, chão molhado joga **lama**, asfalto molhado deixa **spray**, neve deixa **sal**, e quilômetros de asfalto formam a **fuligem de estrada**.
- **Sujando aos poucos, no lugar certo.** A sujeira começa embaixo e nas rodas e vai subindo; a velocidade joga mais alto; a frente da carreta pega o respingo do caminhão. Nada de manchas aparecendo do nada.
- **Pneus realistas.** A banda de rodagem pega o tom da estrada logo, mas como está sempre rodando nunca fica tão suja quanto o resto (a não ser na lama).
- **Carga limpa ao ser carregada.** Uma carga nova numa prancha ou num lowboy (máquinas, tratores, veículos) chega **limpa**, mesmo com a carreta suja, e depois suja por conta própria.
- **O interior fica limpo.** O painel e os bancos vistos pela janela não pegam poeira. Todos os caminhões originais dos dois jogos, com todas as DLCs, já vêm mapeados.
- **A chuva lava** devagar, e a pista continua molhada um tempo depois que ela para.
- **Lavagem no posto.** Pare numa bomba, puxe o freio de mão e aperte **Ctrl+Shift+F9**: o caminhão e a carreta saem limpos. O preço é cobrado do seu banco no jogo (dá para deixar de graça na configuração).
- **A sujeira fica salva.** O seu caminhão e a sua carreta continuam sujos de uma sessão para outra, e a sujeira acompanha os saves do jogo.
- **Só nos seus veículos.** O tráfego fica como está. Uma carreta de empresa e os veículos do frete rápido começam limpos.
- **Rodotrens, bitrens e dollies** também sujam.
- **Funciona com caminhões de mod:** o plugin aprende as peças de qualquer caminhão ou carreta enquanto você dirige.
- **42 idiomas**, seguindo o idioma do jogo.
- **Nada do jogo é alterado:** nenhum `.scs` nem save. A sujeira é desenhada por cima da imagem do próprio jogo, com a luz, os reflexos e as sombras dele.

## No jogo

<p align="center">
  <img src="docs/img/readme/2026-10-31-ats-vnl2025-lowboy-terra-frente.webp" alt="Volvo VNL branco com poeira e fuligem numa estrada de terra" width="49%">
  <img src="docs/img/readme/2026-10-30-ets2-chuva-volvo-fh.webp" alt="Volvo FH preto com sujeira molhada na chuva" width="49%">
</p>

*Esquerda: ATS, poeira de estrada de terra no para-choque, na grade, nas caixas de roda e nas saias. Direita: ETS2, sujeira molhada e escorrida na chuva; a banda de rodagem limpa pelo asfalto.*

<p align="center">
  <img src="docs/img/readme/2026-10-31-ats-lowboy-pa-carregadeira-traseira.webp" alt="A prancha vista de trás com poeira nos pneus e na traseira" width="49%">
  <img src="docs/img/readme/2026-10-31-ats-vnl2025-lowboy-jcb-entardecer.webp" alt="O conjunto com a pá carregadeira no entardecer" width="49%">
</p>

### Lavando o Volvo no posto

<p align="center">
  <img src="docs/img/readme/2026-10-31-ats-lavagem-1-f8-no-posto.webp" alt="Parado numa bomba de combustível no ATS: o aviso do F8 com o preço da lavagem" width="32%">
  <img src="docs/img/readme/2026-10-31-ats-lavagem-2-lavando.png" alt="A tela da lavagem com o caminhão, o preço e a barra de progresso" width="32%">
  <img src="docs/img/readme/2026-10-31-ats-lavagem-3-limpo.webp" alt="Depois da lavagem: o caminhão está limpo" width="32%">
</p>

*Da esquerda para a direita, a sequência no ATS mostra o aviso, a barra de progresso e a confirmação da lavagem. A captura é de uma versão anterior que usava F8. Na versão atual, pare numa bomba, puxe o freio de mão e use **Ctrl+Shift+F9** por padrão. O valor sai da sua conta no jogo (`charge = 0` deixa a lavagem gratuita).*

<p align="center">
  <img src="docs/img/readme/2026-10-31-ats-lavagem-4-conjunto-limpo-na-bomba.webp" alt="O Volvo VNL lavado com a prancha numa bomba da Green Petrol, visto de fora" width="66%">
</p>

*O conjunto depois da lavagem, ainda na bomba: cabine, chassi, rodas e prancha limpos.*

## Compatibilidade

| Item | Situação |
|---|---|
| Jogos | ETS2 **1.62** e ATS **1.62** (versões testadas; as tabelas vêm dos modelos do 1.62). A mesma DLL serve nos dois |
| Sistema | Windows 10/11 64 bits |
| Renderização | **DirectX 11** |
| Caminhões e carretas originais | Todos, com todas as DLCs: o interior e as cargas já vêm mapeados |
| Caminhões e carretas de mods | Funcionam: o plugin aprende as peças dirigindo. O interior visto pela janela usa uma área aproximada da cabine |
| Mods gráficos | Testado com o SnowyMoon (DLSS/iluminação) e com o Weather 3.9 |
| Outros plugins | Testado junto com o [Tire Wear](https://github.com/Rhaiderr/ets2-tire-wear) (desgaste e estouro de pneu) |
| TruckersMP / Convoy | O desenho se desliga sozinho no multiplayer |
| Desempenho | Cerca de 1 ms por quadro nos testes (RTX 4080 Super, 3440x1440): sem queda de FPS perceptível |

## Instalação

1. Baixe o **[ets2-truck-dirt.zip](https://github.com/Rhaiderr/ets2-truck-dirt/releases/latest/download/ets2-truck-dirt.zip)** (versão mais recente; as anteriores ficam em [Releases](https://github.com/Rhaiderr/ets2-truck-dirt/releases)).
2. Com o jogo **fechado**, copie **tudo** o que está na pasta `plugins` do zip para `<pasta do jogo>\bin\win_x64\plugins\`. Crie a pasta `plugins` se ela não existir.
   - ETS2 (Steam): `C:\Program Files (x86)\Steam\steamapps\common\Euro Truck Simulator 2\bin\win_x64\plugins\`
   - ATS (Steam): `C:\Program Files (x86)\Steam\steamapps\common\American Truck Simulator\bin\win_x64\plugins\`
   - São três itens: `ets2_truck_dirt.dll`, `ets2_truck_dirt.ini` e a pasta `ets2_truck_dirt_premap` (os mapas dos caminhões e carretas originais).
   - Joga os dois? Copie os mesmos arquivos para a pasta `plugins` de cada jogo.
3. Abra o jogo. Na primeira vez aparece o aviso de que um plugin usa recursos avançados do SDK: confirme com **OK** (é um aviso do próprio jogo).

Pronto: dirija e a sujeira vai aparecendo. Os logs e a sujeira salva ficam em `Documentos\<jogo>\TruckDirt\`.

**Desinstalar:** apague `ets2_truck_dirt.dll`, `ets2_truck_dirt.ini` e a pasta `ets2_truck_dirt_premap` da pasta `plugins` e, se quiser, a pasta `Documentos\<jogo>\TruckDirt`. Os arquivos do jogo e os seus saves nunca foram alterados.

No jogo, **Shift+F12** abre o menu de plugins (abas Truck Dirt e Mod Hub): tecla da lavagem, relatório de telemetria e níveis de teste da sujeira. **Aplicar** grava a tecla e o relatório no INI; os níveis de teste valem só na sessão.

## Configuração

O arquivo é o `ets2_truck_dirt.ini` da pasta `plugins`; cada chave tem um comentário. Edite com o jogo fechado.

| Seção | Chave | Padrão | Para que serve |
|---|---|---|---|
| `[dust]` | `rate` | `1.0` | A velocidade com que suja: `2.0` duas vezes mais rápido, `0.5` metade |
| `[dust]` | `level` | `-1` | **Teste:** força a sujeira de `0.0` a `1.0`, para ver o efeito na hora (nada é salvo); `-1` = a sujeira real |
| `[wash]` | `key` | `ctrl+shift+f9` | A tecla da lavagem no posto |
| `[wash]` | `game_minutes` | `10` | Minutos de jogo para uma lavagem completa (1–60). As versões compatíveis aceleram o relógio no modo solo. Nas demais, vale a velocidade normal do jogo. |
| `[wash]` | `price_truck`, `price_trailer` | `120`, `180` | O preço da lavagem, em euro (ETS2) ou dólar (ATS) |
| `[wash]` | `charge` | `1` | `1` = cobra a lavagem do seu banco no jogo; `0` = de graça |
| `[lang]` | `code` | `auto` | O idioma dos textos: o do jogo, ou um código como `pt_br` |
| `[probe]` | `csv` | `0` | O relatório de telemetria (`telemetry.csv`); também a chave do menu |
| `[probe]` | `tint` | `2` | `2` desenha a sujeira; `0` não desenha (a sujeira continua sendo calculada e salva) |
| `[compat]` | `enforce` | `1` | Depois de uma atualização do jogo, desliga com segurança a parte do desenho que deixou de servir |

### Começar do zero

A sujeira fica em `Documentos\<jogo>\TruckDirt\dirt_state.txt`, uma linha por caminhão e por carreta sua. Para começar limpo, apague esse arquivo com o jogo fechado (ou lave no posto).

## Limitações conhecidas

- **Só single player.** No TruckersMP e no Convoy o desenho se desliga sozinho.
- **Os vidros ficam limpos** por enquanto: vidro sujo e o jato do limpador vêm numa versão futura.
- **Caminhões de mod:** nos primeiros minutos com um caminhão novo, enquanto o plugin aprende as peças, algumas partes podem ficar sem sujeira. O interior deles usa uma área aproximada da cabine.
- **Todas as carretas de um rodotrem** têm a mesma sujeira (a da primeira).
- **Depois de uma atualização do jogo,** a autoverificação pode desligar o desenho até sair uma versão nova do plugin; o motivo fica no `gpu_probe.log`.
- **Piscadas raras** nos retrovisores numa virada muito rápida da câmera.

## Problemas e feedback

**FPS mais baixo que o normal?** Reinicie o jogo primeiro. Uma sessão longa, ou os primeiros minutos depois de uma
atualização do jogo, podem ficar bem abaixo do que o mesmo lugar dá com o jogo recém-aberto: medido aqui em
06/11/2026, o mesmo ponto na câmera da cabine foi de 46-60 FPS para 70-80 depois de reabrir, com o plugin fazendo
exatamente o mesmo trabalho nos dois casos (o log dele conta os quadros). A câmera da cabine é a mais pesada de
qualquer forma, porque é a única que desenha os espelhos: com os espelhos no máximo, o jogo emite duas a três
vezes mais draws do que na câmera externa. Se reiniciar não resolver, abra uma issue com o log.

Abra uma [issue](https://github.com/Rhaiderr/ets2-truck-dirt/issues) com:
- o jogo (ETS2 ou ATS), o caminhão, a carreta e a carga;
- o arquivo `Documentos\<jogo>\TruckDirt\gpu_probe.log` (ele lista caminhos de arquivos do seu PC, que podem conter seu nome de usuário do Windows: revise antes de postar);
- o que aconteceu, de preferência com um print.

## Conheça meus outros mods

Para sentir a perda de eficiência dos freios numa descida, veja o [Brake Fade](https://github.com/Rhaiderr/ets2-ats-brake-fade#português-brasil).

| [ETS2 & ATS Tire Wear](https://github.com/Rhaiderr/ets2-tire-wear) | [BR Brasil - Clima Real](https://github.com/Rhaiderr/ets2-brbrasil-climate) |
| --- | --- |
| [![ETS2 & ATS Tire Wear](images/projects/ets2-tire-wear.png)](https://github.com/Rhaiderr/ets2-tire-wear) | [![BR Brasil - Clima Real](images/projects/ets2-brbrasil-climate.png)](https://github.com/Rhaiderr/ets2-brbrasil-climate) |
| Desgaste visual e estouro de pneus para ETS2 e ATS. | Temperaturas regionais de verão no painel para ETS2 + BR Brasil. |

*Capas ilustrativas; confira os requisitos e a compatibilidade em cada projeto.*

![ETS2 & ATS Truck Dirt](images/projects/ets2-truck-dirt.png)

*Arte promocional do Truck Dirt.*

## Apoie meu trabalho

Faço plugins de realismo gratuitos para Euro Truck Simulator 2 e American Truck Simulator, feitos e mantidos no meu tempo livre. Se você gosta deles e quer apoiar novas versões e atualizações, você pode ajudar:

<a href="https://buymeacoffee.com/leonardoarouck"><img src="https://rhaiderr.github.io/mod-hub/assets/buy-me-a-coffee.png" alt="Apoie o projeto no Buy Me a Coffee" width="168"></a>

## Licenças e créditos

- Este projeto: [GNU GPL v3.0 ou posterior](LICENSE) (as versões até a 0.1.10 saíram sob MIT). Código-fonte, compilação e como contribuir: [README-dev.md](README-dev.md) e [CONTRIBUTING.md](CONTRIBUTING.md). Os avisos das partes de terceiros embutidas na DLL estão em [THIRD_PARTY_LICENSES.txt](THIRD_PARTY_LICENSES.txt).
- Euro Truck Simulator 2 e American Truck Simulator são marcas da SCS Software. Este projeto não tem ligação com a SCS Software e não distribui arquivos do jogo: os mapas dos caminhões e carretas trazem só números (contagens e medidas das peças), gerados a partir dos modelos do jogo.
