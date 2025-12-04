import random

# Quantidade de linhas do arquivo
QUANTIDADE = 10000   # <-- altere aqui

# Listas simples de nomes
NOMES = ["Roberto", "Fernanda", "Carlos", "Ana", "Bianca", "Mateus",
         "João", "Marcos", "Camila", "Juliana", "Pedro", "Lucas"]

SOBRENOMES = ["Costa", "Fontes", "Silva", "Oliveira", "Souza", "Pereira",
              "Nascimento", "Cardoso", "Almeida", "Teixeira", "Gomes"]


def gerar_cpf():
    """Gera um CPF de 11 dígitos sem validação."""
    return "".join(str(random.randint(0, 9)) for _ in range(11))


def gerar_nome():
    """Gera um nome completo aleatório."""
    return f"{random.choice(NOMES)} {random.choice(SOBRENOMES)}"


def gerar_arquivo():
    with open("input.txt", "w") as f:
        for _ in range(QUANTIDADE):
            cpf = gerar_cpf()
            nome = gerar_nome()
            f.write(f"{cpf} {nome}\n")

    print(f"Arquivo input.txt gerado com {QUANTIDADE} linhas.")


if __name__ == "__main__":
    gerar_arquivo()
