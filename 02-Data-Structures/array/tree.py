from __future__ import annotations
import hashlib
import random
import string
from datetime import datetime
from typing import Optional, Generator, List, TypeVar, Generic

T = TypeVar("T")

# Lista de aves para nomes aleatórios
BIRD_NAMES: List[str] = [
    "Sparrow", "Eagle", "Parrot", "Hawk", "Owl",
    "Penguin", "Falcon", "Woodpecker", "Pigeon", "Seagull"
]

MESSAGES: List[str] = ["Hello World!", "I am human", "I am robot"]


class DataObject:
    """Objeto armazenado em cada nó da árvore."""

    def __init__(self, name: str, size_kb: int) -> None:
        self.name: str = name
        self.timestamp: datetime = datetime.utcnow()
        self.size_kb: int = size_kb
        self.hash: str = self._generate_hash()

    def _generate_hash(self) -> str:
        """Gera um hash único para este objeto."""
        raw_data = f"{self.name}{self.timestamp}{self.size_kb}{random.random()}"
        return hashlib.sha256(raw_data.encode()).hexdigest()

    def send_message(self) -> str:
        """Envia uma mensagem aleatória."""
        return random.choice(MESSAGES)

    def __repr__(self) -> str:
        return (f"DataObject(name={self.name}, size_kb={self.size_kb}, "
                f"timestamp={self.timestamp.isoformat()}, hash={self.hash[:8]}...)")


class Node(Generic[T]):
    """Representa um nó da Árvore Binária."""

    def __init__(self, value: T) -> None:
        self.value: T = value
        self.left: Optional[Node[T]] = None
        self.right: Optional[Node[T]] = None

    def __repr__(self) -> str:
        return f"Node({self.value})"


class BinarySearchTree(Generic[T]):
    """Implementação de uma Árvore Binária de Busca (BST)."""

    def __init__(self) -> None:
        self.root: Optional[Node[T]] = None

    def insert(self, value: T) -> None:
        """Insere um objeto na árvore baseado no hash."""
        if self.root is None:
            self.root = Node(value)
        else:
            self._insert_recursive(self.root, value)

    def _insert_recursive(self, current: Node[T], value: T) -> None:
        if value.hash < current.value.hash:
            if current.left is None:
                current.left = Node(value)
            else:
                self._insert_recursive(current.left, value)
        else:
            if current.right is None:
                current.right = Node(value)
            else:
                self._insert_recursive(current.right, value)

    def inorder(self) -> Generator[T, None, None]:
        """Percorre a árvore em ordem crescente pelo hash."""
        yield from self._inorder_recursive(self.root)

    def _inorder_recursive(self, current: Optional[Node[T]]) -> Generator[T, None, None]:
        if current is not None:
            yield from self._inorder_recursive(current.left)
            yield current.value
            yield from self._inorder_recursive(current.right)

    def __iter__(self) -> Generator[T, None, None]:
        yield from self.inorder()


# -------------------------
# Exemplo de uso
# -------------------------
if __name__ == "__main__":
    bst = BinarySearchTree[DataObject]()

    # Criando 7 nós aleatórios
    for _ in range(7):
        name = random.choice(BIRD_NAMES)
        size_kb = random.randint(10, 5000)  # tamanho em KB
        obj = DataObject(name, size_kb)
        bst.insert(obj)

    print("Árvore (ordem crescente por hash):")
    for obj in bst:
        print(obj, "| Mensagem:", obj.send_message())
