#include <ilcplex/ilocplex.h>
#include <vector>
#include <iostream>
#include <cmath>

using namespace std;

typedef struct Vertex {
    double x;
    double y;
}Vertex;

typedef struct Edge {
    int i;
    int j;
}Edge;

double metric(Vertex edge1, Vertex edge2);
vector<vector<Edge>> findSubtours(vector<Edge> v_edges);
void printData(vector<Vertex> v_vtxs, IloCplex cplex, IloArray<IloNumVarArray> x);

int main() {
    IloEnv env;
    try {
        ifstream reader("./Data/Cities.txt");

        if(!reader.is_open()) {
            cout << "Файл не открыт";
            return 1;
        }

        Vertex edge;
        vector<Vertex> v_vtxs;
        while(reader >> edge.x >> edge.y) {
            v_vtxs.push_back(edge);
        }
        reader.close();

        // Добавляем расстояния
        IloArray<IloNumArray> distance(env, v_vtxs.size());
        for(int i = 0; i != v_vtxs.size(); ++i) {
            distance[i] = IloNumArray(env, v_vtxs.size());
        }

        for(int i = 0; i != v_vtxs.size(); i++) {
            for(int j = 0; j != v_vtxs.size(); j++) {
                distance[i][j] = metric(v_vtxs[i], v_vtxs[j]);
            }
        }

        // Добавляем переменные
        IloArray<IloNumVarArray> x(env, v_vtxs.size());
        for(int i = 0; i != v_vtxs.size(); ++i) {
            x[i] = IloNumVarArray(env, v_vtxs.size(), 0.0, 1.0, ILOINT);
            for(int j = 0; j != v_vtxs.size(); ++j) {
                std::string var_name = "x" + std::to_string(i+1) + '_' + std::to_string(j+1);
                x[i][j].setName(var_name.c_str());
            }
        }

        
        // погнали
        IloModel model(env);

        // ЦФ
        IloExpr obj(env);
        for(int i = 0; i != v_vtxs.size(); ++i) {
            for(int j = 0; j != v_vtxs.size(); ++j) {
                obj += distance[i][j] * x[i][j];
            }
        }
        model.add(IloMinimize(env, obj));
        obj.end();

        // Ограничение 1
        for(int i = 0; i != v_vtxs.size(); ++i) {
            IloExpr res(env);
            for(int j = 0; j != v_vtxs.size(); ++j) {
                res += x[i][j];
            }
            model.add(res == 1);
            res.end();
        }

        // Ограничение 2
        for(int i = 0; i != v_vtxs.size(); ++i) {
            IloExpr res(env);
            for(int j = 0; j != v_vtxs.size(); ++j) {
                res += x[j][i];
            }
            model.add(res == 1);
            res.end();
        }

        // Ограничение 3
        for(int i = 0; i != v_vtxs.size(); ++i) {
            model.add(x[i][i] == 0);
        }

        // Решаем
        IloCplex cplex(env);
        cplex.extract(model);
        if(!cplex.solve()) {
            cout << "Задача не решилась :(" << endl;
            return 1;
        }

        vector<Edge> v_edges;
        for(int i = 0; i < v_vtxs.size(); ++i) {
            Edge edg;
            for(int j = 0; j < v_vtxs.size(); ++j) {
                if(cplex.getValue(x[i][j]) != 0) {
                    edg.i = i;
                    edg.j = j;
                    v_edges.push_back(edg);
                }
            }
        } vector<vector<Edge>> v_subtours = findSubtours(v_edges);
        for(int i = 0; i != v_subtours.size(); ++i) {
            for(int j = 0; j != v_subtours[i].size(); ++j) {
                cout << v_subtours[i][j].i << "->" << v_subtours[i][j].j << endl;
            }
            cout << "-------" << endl;
        }



        // Входим в цикл
        int attentions = 0;
        while (v_subtours.size() != 1  && attentions < 50) {

            for(int i = 0; i < v_subtours.size() - 1; ++i) {
                IloExpr rep(env);
                for(int k = 0; k < v_subtours[i].size(); ++k) {
                    rep += x[v_subtours[i][k].i][v_subtours[i][k].j];
                }
                int capacity = v_subtours[i].size() - 1;
                model.add(rep <= capacity);
                rep.end();
            }

            cplex.extract(model);
            if(!cplex.solve()) {
                cout << "Задача не решилась :(" << endl;
                return 1;
            }
            attentions++;

            v_edges.clear();
            for(int i = 0; i < v_vtxs.size(); ++i) {
                Edge edg;
                for(int j = 0; j < v_vtxs.size(); ++j) {
                    if(cplex.getValue(x[i][j]) != 0) {
                        edg.i = i;
                        edg.j = j;
                        v_edges.push_back(edg);
                    }
                }
            } v_subtours = findSubtours(v_edges);
            for(int i = 0; i != v_subtours.size(); ++i) {
            for(int j = 0; j != v_subtours[i].size(); ++j) {
                cout << v_subtours[i][j].i << "->" << v_subtours[i][j].j << endl;
            }
            cout << "-------" << endl;
        }

        }
        // Печатаем
        cout << "Оптимальный ответ: " << cplex.getObjValue() << endl;


        printData(v_vtxs, cplex, x);
        // ofstream output("output.txt");
        // for(int i = 0; i != v_vtxs.size(); ++i) {
        //     for(int j = 0; j != v_vtxs.size(); ++j) {
        //         if(cplex.getValue(x[i][j]) != 0) output << i << "->" << j << endl;
        //     }
        // }
        // output.close();



        cplex.end();
        model.end();

    } catch (...) {
        std::cerr << "Undefined error occured!" << endl;
    }
    env.end();
}

double metric(Vertex edge1, Vertex edge2) {
    return sqrt((edge1.x - edge2.x) * (edge1.x - edge2.x) + (edge1.y - edge2.y)*(edge1.y - edge2.y));
}


vector<vector<Edge>> findSubtours(vector<Edge> v_edges) {
    vector<vector<Edge>> v_subtours;
    vector<bool> visited(v_edges.size(), false);
    for(int i = 0; i != v_edges.size(); ++i) {
        if(!visited[i]) {
            vector<Edge> subtour;
            visited[i] = true;
            int current = i;
            subtour.push_back(v_edges[current]);
            current = subtour.back().j;
            visited[current] = true;
            while(current != i) {
                subtour.push_back(v_edges[current]);
                current = subtour.back().j;
                visited[current] = true;
            }
            v_subtours.push_back(subtour);
        }
    }
    return v_subtours;
}


void printData(vector<Vertex> v_vtxs, IloCplex cplex, IloArray<IloNumVarArray> x) {
    ofstream output("graph.dot");
    output << "digraph G {" << endl;
    output << "layout=neato;" << endl;
    output << "overlap=false;" << endl;
    output << "splines=true;" << endl;
    output << "node [shape=circle, style=filled, fillcolor=lightblue];" << endl;

    for(int i = 0; i != v_vtxs.size(); ++i) {
        output << i << ' ' << "[pos=\"" << v_vtxs[i].x << ',' << v_vtxs[i].y << "!\"];" << endl;
    }

    for(int i = 0; i != v_vtxs.size(); ++i) {
        for(int j = 0; j != v_vtxs.size(); ++j) {
            if(cplex.getValue(x[i][j]) != 0) output << i << " -> " << j << endl;
        }
    }
    output << '}' << endl;
    output.close();
}