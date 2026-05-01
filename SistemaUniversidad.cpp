#include <iostream>
#include <windows.h>
#include <sqlext.h>
#include <string>

using namespace std;

SQLHENV hEnv;
SQLHDBC hDbc;

bool conectar() {

    SQLRETURN ret;

    SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &hEnv);

    SQLSetEnvAttr(
        hEnv,
        SQL_ATTR_ODBC_VERSION,
        (void*)SQL_OV_ODBC3,
        0
    );

    SQLAllocHandle(SQL_HANDLE_DBC, hEnv, &hDbc);

    SQLWCHAR connStr[] = L"DSN=MiConexion;";

    ret = SQLDriverConnect(
        hDbc,
        NULL,
        connStr,
        SQL_NTS,
        NULL,
        0,
        NULL,
        SQL_DRIVER_COMPLETE
    );

    if (SQL_SUCCEEDED(ret)) {

        cout << "Conexion exitosa a MySQL!" << endl;

        return true;

    }
    else {

        cout << "Error de conexion." << endl;

        return false;

    }

}

void insertarAlumno() {

    SQLHSTMT hStmt;

    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hStmt);

    string nombres, apellidos, carnet;

    cin.ignore();

    cout << "Ingrese nombres: ";
    getline(cin, nombres);

    cout << "Ingrese apellidos: ";
    getline(cin, apellidos);

    cout << "Ingrese carnet: ";
    getline(cin, carnet);

    string consulta =
        "INSERT INTO alumnos(nombres, apellidos, carnet) VALUES('" +
        nombres + "','" +
        apellidos + "','" +
        carnet + "')";

    SQLRETURN ret = SQLExecDirectA(
        hStmt,
        (SQLCHAR*)consulta.c_str(),
        SQL_NTS
    );

    if (SQL_SUCCEEDED(ret)) {

        cout << "\nAlumno insertado correctamente!\n";

    }
    else {

        cout << "\nError al insertar alumno.\n";

    }

    SQLFreeHandle(SQL_HANDLE_STMT, hStmt);

}

void listarAlumnos() {

    SQLHSTMT hStmt;

    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hStmt);

    SQLRETURN ret = SQLExecDirectA(
        hStmt,
        (SQLCHAR*)"SELECT * FROM alumnos",
        SQL_NTS
    );

    if (SQL_SUCCEEDED(ret)) {

        SQLINTEGER id;

        SQLCHAR nombres[100];
        SQLCHAR apellidos[100];
        SQLCHAR carnet[50];

        cout << "\n===== LISTA DE ALUMNOS =====\n\n";

        while (SQLFetch(hStmt) == SQL_SUCCESS) {

            SQLGetData(hStmt, 1, SQL_C_LONG, &id, 0, NULL);

            SQLGetData(hStmt, 2, SQL_C_CHAR, nombres, sizeof(nombres), NULL);

            SQLGetData(hStmt, 3, SQL_C_CHAR, apellidos, sizeof(apellidos), NULL);

            SQLGetData(hStmt, 4, SQL_C_CHAR, carnet, sizeof(carnet), NULL);

            cout << "ID: " << id << endl;

            cout << "Nombres: " << nombres << endl;

            cout << "Apellidos: " << apellidos << endl;

            cout << "Carnet: " << carnet << endl;

            cout << "------------------------\n";

        }

    }
    else {

        cout << "Error al listar alumnos.\n";

    }

    SQLFreeHandle(SQL_HANDLE_STMT, hStmt);

}

void insertarCurso() {

    SQLHSTMT hStmt;

    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hStmt);

    string nombreCurso, codigoCurso;

    cin.ignore();

    cout << "Ingrese nombre del curso: ";
    getline(cin, nombreCurso);

    cout << "Ingrese codigo del curso: ";
    getline(cin, codigoCurso);

    string consulta =
        "INSERT INTO cursos(nombre, codigo) VALUES('" +
        nombreCurso + "','" +
        codigoCurso + "')";

    SQLRETURN ret = SQLExecDirectA(
        hStmt,
        (SQLCHAR*)consulta.c_str(),
        SQL_NTS
    );

    if (SQL_SUCCEEDED(ret)) {

        cout << "\nCurso insertado correctamente!\n";

    }
    else {

        cout << "\nError al insertar curso.\n";

    }

    SQLFreeHandle(SQL_HANDLE_STMT, hStmt);

}

void listarCursos() {

    SQLHSTMT hStmt;

    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hStmt);

    SQLRETURN ret = SQLExecDirectA(
        hStmt,
        (SQLCHAR*)"SELECT * FROM cursos",
        SQL_NTS
    );

    if (SQL_SUCCEEDED(ret)) {

        SQLINTEGER id;

        SQLCHAR nombre[100];
        SQLCHAR codigo[50];

        cout << "\n===== LISTA DE CURSOS =====\n\n";

        while (SQLFetch(hStmt) == SQL_SUCCESS) {

            SQLGetData(hStmt, 1, SQL_C_LONG, &id, 0, NULL);

            SQLGetData(hStmt, 2, SQL_C_CHAR, nombre, sizeof(nombre), NULL);

            SQLGetData(hStmt, 3, SQL_C_CHAR, codigo, sizeof(codigo), NULL);

            cout << "ID: " << id << endl;

            cout << "Curso: " << nombre << endl;

            cout << "Codigo: " << codigo << endl;

            cout << "------------------------\n";

        }

    }
    else {

        cout << "Error al listar cursos.\n";

    }

    SQLFreeHandle(SQL_HANDLE_STMT, hStmt);

}

void menuPrincipal() {

    int opcion;

    do {

        cout << "\n===== SISTEMA UNIVERSIDAD =====\n";

        cout << "1. Insertar alumno\n";
        cout << "2. Listar alumnos\n";
        cout << "3. Insertar curso\n";
        cout << "4. Listar cursos\n";
        cout << "5. Salir\n";

        cout << "Seleccione una opcion: ";

        cin >> opcion;

        switch (opcion) {

        case 1:
            insertarAlumno();
            break;

        case 2:
            listarAlumnos();
            break;

        case 3:
            insertarCurso();
            break;

        case 4:
            listarCursos();
            break;

        case 5:
            cout << "Saliendo...\n";
            break;

        default:
            cout << "Opcion invalida\n";

        }

    } while (opcion != 5);

}

int main() {

    if (conectar()) {

        menuPrincipal();

    }

    SQLDisconnect(hDbc);

    SQLFreeHandle(SQL_HANDLE_DBC, hDbc);

    SQLFreeHandle(SQL_HANDLE_ENV, hEnv);

    return 0;

}