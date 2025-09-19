#include <ilcplex/ilocplex.h>
#include <cmath>
#include <math.h>
#include <vector>
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <iostream>
#include <fstream>
#include <ctime>
#include <algorithm>

using namespace std;

const int INF = 10000;

struct My_struct_arcs {
	IloNumVar P;
	IloNumVar flow_arc;
	IloNumVar y;
	IloNum cost;
	IloNum dist;
	int i,j;
};


int main(int argc, char** argv) {
	IloEnv env;
	try {

		int nombre_points;
		int num_lines;
		int root = 0; // корневая вершина дерева

		IloNum min, max;


		vector<My_struct_arcs> edges;
		IloNumArray demand(env, nombre_points);

		// прочитали данные о запросе в каждой вершине
		ifstream file_data_nodes("Data/test25_nodes.txt");
		if (!file_data_nodes) cerr << "Impossible open file!" << endl;
		else {
			file_data_nodes >> nombre_points;
			for (int i = 0; i < nombre_points; i++)
			{
				int id, d;
				file_data_nodes >> id >> d;
				demand.add(d);
			}
		}
		file_data_nodes.close();



		// читаем данные о ребрах графа и весах на них
		ifstream file_data_edges("Data/test25_edges.txt");
		if (!file_data_edges) cerr << "Impossible open file!" << endl;
		else {
			file_data_edges >> num_lines;

			IloNumVarArray flow_arc(env, num_lines * 2, 0.0, 1.0, ILOFLOAT);
			IloNumVarArray y_arc(env, num_lines * 2, 0.0, 1.0, ILOINT);


			int cnt = 0;

			for (int indi = 0; indi < num_lines; indi++)
			{
				int i, j;
				IloNum cost;
				file_data_edges >> i >> j >> cost;

				My_struct_arcs arc1;

				arc1.i = i; arc1.j = j; arc1.cost = cost;
				arc1.flow_arc = flow_arc[cnt];
				arc1.y = y_arc[cnt];

				edges.push_back(arc1);
				cnt++;

				My_struct_arcs arc2;

				arc2.i = j; arc2.j = i; arc2.cost = cost;
				arc2.flow_arc = flow_arc[cnt];
				arc2.y = y_arc[cnt];

				edges.push_back(arc2);
				cnt++;
			}

		}

		file_data_edges.close();



		//добавляем ограничения в модель:

		IloModel model(env);

		// Ограничение 1: структура решения должна быть дерево
		for (int j = 0; j < nombre_points; j++)
		{
			int cnt = 0;
			IloExpr res(env); // переменная-выражение для записи строки ограничения или целевой функции

			for (size_t t = 0; t < edges.size(); t++)
				if (edges[t].j == j)
				{
					res += edges[t].y;
					cnt++;
				}
			if (j != root)
				model.add(res == 1.0);
			else
				model.add(res == 0.0);

			res.end();
		}


		// Ограничение 2: в каждом узле графа должно выполняться условие сохранение потока, т.е. сколько вошло, столько и вышло за минусом потребления в узле
		for (int j = 0; j < nombre_points; j++) {
			if (j != root) {
				int cnt = 0;
				IloExpr res(env); // переменная-выражение для записи строки ограничения или целевой функции
				//
				// сделать саомстоятельно!
				//
				res.end();
			}
		}

		// Objective_func:
		IloExpr obj(env);

		for (size_t t = 0; t < edges.size(); t++)
			obj += edges[t].cost * edges[t].flow_arc;

		model.add(IloMinimize(env, obj));
		obj.end();

		cout << edges.size() << endl;



		IloCplex cplex(env);
		cplex.extract(model);


		//	   	cplex.setParam(IloCplex::RelObjDif, 0.3);
		//		cplex.setParam(IloCplex::TiLim, 100);
		//		cplex.setParam(IloCplex::WorkMem, 2048.0);

		cplex.solve();
		cplex.out() << "Optimal value:" << cplex.getObjValue() << endl;

		for (size_t t = 0; t < edges.size(); t++)
		{
			cout << edges[t].i << " " << edges[t].j << " " << cplex.getValue(edges[t].y) << endl;
		}

		cplex.end(); model.end();
	}
	catch (IloException& e) { cerr << "ERROR: " << e.getMessage() << endl; }
	catch (...) { cerr << "Error" << endl; }

	int flag;
	cin >> flag;

	env.end();
	return 0;
}