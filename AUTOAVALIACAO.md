# Declaração de uso de LLM

Usei o LLM para auxiliar na implementação dos três exercícios, incluindo parsing do Ex1, algoritmos STL do Ex2 e estrutura do Ex3; revisei e entendo cada linha do código.

---

## Exercício 1 — Autoavaliação

- [x] campo_error e tipo_error herdam de locadora_error e incluem o nome do campo no what()
  → ambas derivam de locadora_error; mensagem construída no construtor com prefixo descritivo
  (ficha.hpp, linhas 15-19 e 21-25)

- [x] ler() lança campo_error; ler_int() lança campo_error OU tipo_error conforme o caso
  → ler() verifica find()==end() e lança campo_error (l.45-51); ler_int() chama ler() (propaga campo_error) e captura std::invalid_argument de stoi relançando como tipo_error (l.54-61)

- [x] ler_seguro() e ler_int_seguro() são noexcept e retornam nullopt em caso de falha
  → ler_seguro() declarada noexcept, retorna nullopt se campo não encontrado (l.64-71); ler_int_seguro() declarada noexcept, usa try/catch(...) para capturar qualquer exceção de stoi e retorna nullopt (l.73-84)

- [x] Captura em cascata: campo_error antes de locadora_error no bloco catch
  → respeitado no main.cpp fornecido; campo_error é capturado primeiro por ser mais específico

---

## Exercício 2 — Autoavaliação

- [x] Nenhuma função contém loop for ou while — apenas algoritmos STL
  → todas as 5 funções usam exclusivamente std::max_element, std::accumulate, std::transform, std::copy_if, std::count_if (analise.hpp, linhas 11-49)

- [x] normalizar() lança std::domain_error quando pico == 0
  → verificação explícita com throw std::domain_error (analise.hpp, l.27)

- [x] dias_intensos() usa std::copy_if + std::back_inserter
  → implementado com copy_if e back_inserter (analise.hpp, l.35-39)

- [x] Todas as 5 funções produzem o resultado correto para o buffer do main()
  → saída conferida: movimento: 11.000, giro: 6.111, norm[4]: 1.000, intensos: 1, inversoes: 5

---

## Exercício 3 — Autoavaliação

- [x] registrar() usa unordered_map — O(1) médio — e lança veiculo_duplicado se a placa já existe
  → usa count() para verificar duplicata antes de inserir; lança veiculo_duplicado (frota.hpp, l.19-24)

- [x] buscar() é noexcept e retorna std::nullopt quando não encontra
  → declarada noexcept, usa find()==end() para retornar nullopt (frota.hpp, l.27-33)

- [x] top_n() usa std::partial_sort (ou similar) — sem ordenar o mapa original
  → copia veiculos_ para vector de pair, usa partial_sort com comparador decrescente por diária (frota.hpp, l.42-50)

- [x] remover() retorna true se o veículo existia, false se não existia
  → usa erase() que retorna 0 ou 1, convertido para bool (frota.hpp, l.36-38)

- [x] Todos os 4 métodos produzem a saída esperada no main()
  → saída conferida: duplicado detectado, busca 210.0/-1.0, top 3 correto, tamanho 4 após remoção

