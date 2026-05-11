#pragma onсe
class Matrix{
    double**data;
    int rows;
    int cols;
    private:
    void alloc_memory();
    void dealloce_memory();
    public:
    Matrix (int n);
    Matrix(int n, int m, double value=0);
    void m_zero();
    ~Matrix ();
    double get(int i,int j);
    void set(int i,int j,double value);
    int get_height();
    int get_width();
    void negate();
    /**
     * @throws std::invalid_argument if sizes of matrices are incompatible
     */
    void add_in_place(Matrix &other);
    Matrix multiply(Matrix &other);
    Matrix(const Matrix&other);
    Matrix& operator=(const Matrix& other);
    Matrix& operator+=(const Matrix& other);
    Matrix& operator -=(const Matrix& other);
    Matrix& operator*=(double mult);
    Matrix& operator /=(double scalar);
    Matrix operator+(const Matrix& other)const;
    Matrix operator-(const Matrix&other)const;
    Matrix operator*(const Matrix& other)const;
    Matrix operator*(double mult)const;
    Matrix operator/(double scalar)const;
    friend Matrix operator*(double scalar,const Matrix);
    friend Matrix operator-(const Matrix& other);
};
 Matrix operator*(double scalar,const Matrix&other);
 Matrix operator-(const Matrix& other);

