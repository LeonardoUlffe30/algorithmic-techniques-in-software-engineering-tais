#include <deque>
#include <limits>
#include "DigrafoValorado.h"
#include "IndexPQ.h"

using Camino = std::deque<int>;

template <typename Valor>
class Dijkstra {
public:
	Dijkstra(DigrafoValorado<Valor> const& g, std::vector<Valor> v, Valor umbral) : // modificar para minimo de longitud
		dist(g.V(), INF), pq(g.V()), umbral(umbral), sum(0) {
		for (int i = 0; i < v.size(); i++) {
			pq.push(v[i], 0);
			dist[v[i]] = 0;
		}
		while (!pq.empty()) {
			int v = pq.top().elem; pq.pop();
			if (dist[v] <= umbral) { 
				sum += 1; 
				for (auto a : g.ady(v)) {
					relajar(a);
				}
			}
		}
	}

	Valor distancia(int v) const { return dist[v]; }
	Valor suma() { return sum; }

private:
	const Valor INF = std::numeric_limits<Valor>::max();
	std::vector<Valor> v;
	std::vector<Valor> dist;
	IndexPQ<Valor> pq;
	Valor umbral;
	int sum;
	
	void relajar(AristaDirigida<Valor> a) {
		int v = a.desde(), w = a.hasta();
		if (dist[w] > dist[v] + a.valor()) {
			dist[w] = dist[v] + a.valor();
			pq.update(w, dist[w]);
		}
	}

};
