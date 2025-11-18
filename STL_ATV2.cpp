#include <iostream>
#include <vector>
#include <list>
#include <set>
#include <map>
#include <string>
#include <algorithm>
using namespace std;

// classe Produto
class Produto {
public:
    string nome;
    string categoria;
    double preco;
    int estoque;

    Produto(string n, string c, double p, int e)
        : nome(n), categoria(c), preco(p), estoque(e) {}

    void exibir() const {
        cout << nome << " | Categoria: " << categoria
             << " | Preço: R$" << preco
             << " | Estoque: " << estoque << endl;
    }
};

int main() {
    vector<Produto> produtos;             
    set<string> categorias;                
    map<string, int> qtdPorCategoria;      
    map<string, double> valorPorCategoria; 
    list<string> historicoVendas;          

    // NOVOS PRODUTOS
    produtos.push_back(Produto("Caderno Universitário", "Papelaria", 18.50, 40));
    produtos.push_back(Produto("Caneta Esferográfica Azul", "Papelaria", 2.50, 200));
    produtos.push_back(Produto("Grampeador", "Escritório", 29.90, 15));
    produtos.push_back(Produto("Calculadora Científica", "Eletrônicos", 89.90, 10));
    produtos.push_back(Produto("Pasta Catálogo 50 Folhas", "Organização", 14.90, 25));

    for (const auto& p : produtos) {
        categorias.insert(p.categoria);
        qtdPorCategoria[p.categoria]++;
        valorPorCategoria[p.categoria] += p.preco * p.estoque;
    }

    cout << "INVENTÁRIO ATUAL\n";
    for (const auto& p : produtos) p.exibir();

    cout << "\nCATEGORIAS\n";
    for (const auto& c : categorias) cout << "- " << c << endl;

    cout << "\nQUANTIDADE POR CATEGORIA\n";
    for (const auto& par : qtdPorCategoria)
        cout << par.first << ": " << par.second << " produto(s)" << endl;

    cout << "\nVALOR TOTAL POR CATEGORIA\n";
    for (const auto& par : valorPorCategoria)
        cout << par.first << ": R$" << par.second << endl;

    // buscar produto por nome
    string busca = "Grampeador";
    cout << "\nBuscando produto: " << busca << endl;
    auto it = find_if(produtos.begin(), produtos.end(),
                      [&busca](const Produto& p) { return p.nome == busca; });
    if (it != produtos.end()) {
        cout << "Produto encontrado: ";
        it->exibir();
    } else {
        cout << "Produto não encontrado.\n";
    }

    // listar produtos de uma categoria 
    string catBusca = "Papelaria";
    cout << "\nProdutos da categoria '" << catBusca << "':\n";
    for (const auto& p : produtos)
        if (p.categoria == catBusca)
            p.exibir();

    // registrar uma venda
    string venda = "Caderno Universitário";
    cout << "\nRegistrando venda de: " << venda << endl;
    for (auto& p : produtos) {
        if (p.nome == venda && p.estoque > 0) {
            p.estoque--;
            historicoVendas.push_back(venda);
            valorPorCategoria[p.categoria] -= p.preco;
            cout << "Venda registrada com sucesso!\n";
            break;
        }
    }

    // mostrar histórico de vendas 
    cout << "\nHISTÓRICO DE VENDAS\n";
    for (const auto& item : historicoVendas)
        cout << "- " << item << endl;

    // valor total do inventário
    double total = 0;
    for (const auto& p : produtos)
        total += p.preco * p.estoque;

    cout << "\nValor total do inventário: R$" << total << endl;

    return 0;
}
