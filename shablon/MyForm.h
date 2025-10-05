#pragma once
#include "Compressor.h"

namespace PatternCompression {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    public ref class MainForm : public System::Windows::Forms::Form
    {
    public:
        MainForm(void)
        {
            InitializeComponent();
        }

    protected:
        ~MainForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private: PictureBox^ pictureBoxOriginal;
    private: PictureBox^ pictureBoxCompressed;
    private: Button^ buttonLoad;
    private: Button^ buttonCompress;
    private: Label^ label1;
    private: Label^ label2;
    private: OpenFileDialog^ openFileDialog1;
    private: System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
           void InitializeComponent(void)
           {
               this->pictureBoxOriginal = (gcnew PictureBox());
               this->pictureBoxCompressed = (gcnew PictureBox());
               this->buttonLoad = (gcnew Button());
               this->buttonCompress = (gcnew Button());
               this->label1 = (gcnew Label());
               this->label2 = (gcnew Label());
               this->openFileDialog1 = (gcnew OpenFileDialog());
               this->SuspendLayout();
               // 
               // pictureBoxOriginal
               // 
               this->pictureBoxOriginal->BorderStyle = BorderStyle::FixedSingle;
               this->pictureBoxOriginal->Location = System::Drawing::Point(12, 40);
               this->pictureBoxOriginal->Name = L"pictureBoxOriginal";
               this->pictureBoxOriginal->Size = System::Drawing::Size(350, 350);
               this->pictureBoxOriginal->SizeMode = PictureBoxSizeMode::Zoom;
               // 
               // pictureBoxCompressed
               // 
               this->pictureBoxCompressed->BorderStyle = BorderStyle::FixedSingle;
               this->pictureBoxCompressed->Location = System::Drawing::Point(400, 40);
               this->pictureBoxCompressed->Name = L"pictureBoxCompressed";
               this->pictureBoxCompressed->Size = System::Drawing::Size(350, 350);
               this->pictureBoxCompressed->SizeMode = PictureBoxSizeMode::Zoom;
               // 
               // buttonLoad
               // 
               this->buttonLoad->Location = System::Drawing::Point(12, 410);
               this->buttonLoad->Name = L"buttonLoad";
               this->buttonLoad->Size = System::Drawing::Size(120, 30);
               this->buttonLoad->Text = L"📁 Загрузить";
               this->buttonLoad->UseVisualStyleBackColor = true;
               this->buttonLoad->Click += gcnew EventHandler(this, &MainForm::buttonLoad_Click);
               // 
               // buttonCompress
               // 
               this->buttonCompress->Location = System::Drawing::Point(180, 410);
               this->buttonCompress->Name = L"buttonCompress";
               this->buttonCompress->Size = System::Drawing::Size(150, 30);
               this->buttonCompress->Text = L"⚙️ Сжать шаблонами";
               this->buttonCompress->UseVisualStyleBackColor = true;
               this->buttonCompress->Click += gcnew EventHandler(this, &MainForm::buttonCompress_Click);
               // 
               // label1
               // 
               this->label1->AutoSize = true;
               this->label1->Location = System::Drawing::Point(12, 20);
               this->label1->Text = L"Оригинал:";
               // 
               // label2
               // 
               this->label2->AutoSize = true;
               this->label2->Location = System::Drawing::Point(400, 20);
               this->label2->Text = L"После сжатия:";
               // 
               // MainForm
               // 
               this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
               this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
               this->ClientSize = System::Drawing::Size(770, 460);
               this->Controls->Add(this->label1);
               this->Controls->Add(this->label2);
               this->Controls->Add(this->buttonCompress);
               this->Controls->Add(this->buttonLoad);
               this->Controls->Add(this->pictureBoxCompressed);
               this->Controls->Add(this->pictureBoxOriginal);
               this->Text = L"Сжатие методом шаблонов";
               this->ResumeLayout(false);
               this->PerformLayout();
           }
#pragma endregion

    private: System::Void buttonLoad_Click(System::Object^ sender, System::EventArgs^ e) {
        openFileDialog1->Filter = "Изображения|*.png;*.jpg;*.bmp";
        if (openFileDialog1->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
            pictureBoxOriginal->Image = Bitmap::FromFile(openFileDialog1->FileName);
        }
    }

    private: System::Void buttonCompress_Click(System::Object^ sender, System::EventArgs^ e) {
        if (pictureBoxOriginal->Image == nullptr) {
            MessageBox::Show("Сначала загрузите изображение!");
            return;
        }

        Bitmap^ input = gcnew Bitmap(pictureBoxOriginal->Image);
        Compressor^ comp = gcnew Compressor(4); // блок 4x4
        Bitmap^ output = comp->Compress(input);

        pictureBoxCompressed->Image = output;
    }
    };
}
