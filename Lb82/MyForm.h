#pragma once
#include <cstdlib>
#include <ctime>
namespace Lb82 {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for MyForm
	/// </summary>
	public ref class MyForm : public System::Windows::Forms::Form
	{
	public:
		MyForm(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~MyForm()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::DataGridView^ dataGridView1;
	protected:
	private: System::Windows::Forms::Button^ button1;

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->button1 = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			// 
			// dataGridView1
			// 
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Location = System::Drawing::Point(72, 28);
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->RowHeadersWidth = 51;
			this->dataGridView1->Size = System::Drawing::Size(530, 532);
			this->dataGridView1->TabIndex = 0;
			// 
			// button1
			// 
			this->button1->Location = System::Drawing::Point(680, 165);
			this->button1->Name = L"button1";
			this->button1->Size = System::Drawing::Size(388, 135);
			this->button1->TabIndex = 1;
			this->button1->Text = L"Обчислити суму квадратів";
			this->button1->UseVisualStyleBackColor = true;
			this->button1->Click += gcnew System::EventHandler(this, &MyForm::button1_Click);
			// 
			// MyForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1105, 566);
			this->Controls->Add(this->button1);
			this->Controls->Add(this->dataGridView1);
			this->Name = L"MyForm";
			this->Text = L"MyForm";
			this->Load += gcnew System::EventHandler(this, &MyForm::MyForm_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);

		}
#pragma endregion
	private: System::Void MyForm_Load(System::Object^ sender, System::EventArgs^ e) {
		srand(static_cast<unsigned int>(time(0)));

		int cols = 5;
		dataGridView1->ColumnCount = cols;
		for (int j = 0; j < cols; j++) {
			dataGridView1->Columns[j]->Name = "Стовпець " + (j + 1).ToString();
		}
	}
	private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {
		int rows = 4;
		int cols = 5;

		// Створення динамічного двовимірного масиву
		int** arr = new int* [rows];
		for (int i = 0; i < rows; i++) {
			arr[i] = new int[cols];
		}

		// Заповнення випадковими числами від -10 до 10
		for (int i = 0; i < rows; i++) {
			for (int j = 0; j < cols; j++) {
				arr[i][j] = rand() % 21 - 10;
			}
		}

		// Налаштування стовпців і виведення масиву у DataGridView
		dataGridView1->Rows->Clear();
		dataGridView1->ColumnCount = cols;
		for (int j = 0; j < cols; j++) {
			dataGridView1->Columns[j]->Name = "Стовпець " + (j + 1).ToString();
		}

		for (int i = 0; i < rows; i++) {
			array<Object^>^ rowValues = gcnew array<Object^>(cols);
			for (int j = 0; j < cols; j++) {
				rowValues[j] = arr[i][j];
			}
			dataGridView1->Rows->Add(rowValues);
		}

		// Обчислення суми квадратів елементів двовимірного масиву
		long long sumSquares = 0;
		for (int i = 0; i < rows; i++) {
			for (int j = 0; j < cols; j++) {
				long long val = arr[i][j];
				sumSquares += val * val;
			}
		}

		// Якщо додала label1 на форму — розкоментуй рядок нижче:
		// label1->Text = "Сума квадратів елементів: " + sumSquares.ToString();

		String^ message = String::Format("Сума квадратів елементів двовимірного масиву: {0}", sumSquares);
		MessageBox::Show(message);

		// Звільнення пам'яті динамічного двовимірного масиву
		for (int i = 0; i < rows; i++) {
			delete[] arr[i];
		}
		delete[] arr;
	}
	};
}
