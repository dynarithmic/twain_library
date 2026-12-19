
namespace TWAINDemo
{
    partial class SourcePropsDlg
    {
        /// <summary>
        /// Required designer variable.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        /// Clean up any resources being used.
        /// </summary>
        /// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Windows Form Designer generated code

        /// <summary>
        /// Required method for Designer support - do not modify
        /// the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            this.groupBox1 = new System.Windows.Forms.GroupBox();
            this.edVersion = new System.Windows.Forms.TextBox();
            this.edVersionInfo = new System.Windows.Forms.TextBox();
            this.edManufacturer = new System.Windows.Forms.TextBox();
            this.edFamilyName = new System.Windows.Forms.TextBox();
            this.edProductName = new System.Windows.Forms.TextBox();
            this.label5 = new System.Windows.Forms.Label();
            this.label4 = new System.Windows.Forms.Label();
            this.label3 = new System.Windows.Forms.Label();
            this.label2 = new System.Windows.Forms.Label();
            this.label1 = new System.Windows.Forms.Label();
            this.groupBox2 = new System.Windows.Forms.GroupBox();
            this.btnListBadCaps = new System.Windows.Forms.Button();
            this.chkResetCapsOnExit = new System.Windows.Forms.CheckBox();
            this.btnResetAllCaps = new System.Windows.Forms.Button();
            this.btnTestCap = new System.Windows.Forms.Button();
            this.label8 = new System.Windows.Forms.Label();
            this.label7 = new System.Windows.Forms.Label();
            this.label6 = new System.Windows.Forms.Label();
            this.listCaps = new System.Windows.Forms.ListBox();
            this.edExtendedCaps = new System.Windows.Forms.TextBox();
            this.edCustomCaps = new System.Windows.Forms.TextBox();
            this.edTotalCaps = new System.Windows.Forms.TextBox();
            this.GroupBox3 = new System.Windows.Forms.GroupBox();
            this.btnRefreshCustomData = new System.Windows.Forms.Button();
            this.btnShowUIOnly = new System.Windows.Forms.Button();
            this.txtDSData = new System.Windows.Forms.TextBox();
            this.TextBox1 = new System.Windows.Forms.TextBox();
            this.TextBox2 = new System.Windows.Forms.TextBox();
            this.TextBox3 = new System.Windows.Forms.TextBox();
            this.groupBox4 = new System.Windows.Forms.GroupBox();
            this.txtJSON = new System.Windows.Forms.TextBox();
            this.textBox5 = new System.Windows.Forms.TextBox();
            this.textBox6 = new System.Windows.Forms.TextBox();
            this.textBox7 = new System.Windows.Forms.TextBox();
            this.OKbutton = new System.Windows.Forms.Button();
            this.groupBox1.SuspendLayout();
            this.groupBox2.SuspendLayout();
            this.GroupBox3.SuspendLayout();
            this.groupBox4.SuspendLayout();
            this.SuspendLayout();
            // 
            // groupBox1
            // 
            this.groupBox1.Controls.Add(this.edVersion);
            this.groupBox1.Controls.Add(this.edVersionInfo);
            this.groupBox1.Controls.Add(this.edManufacturer);
            this.groupBox1.Controls.Add(this.edFamilyName);
            this.groupBox1.Controls.Add(this.edProductName);
            this.groupBox1.Controls.Add(this.label5);
            this.groupBox1.Controls.Add(this.label4);
            this.groupBox1.Controls.Add(this.label3);
            this.groupBox1.Controls.Add(this.label2);
            this.groupBox1.Controls.Add(this.label1);
            this.groupBox1.Location = new System.Drawing.Point(11, 9);
            this.groupBox1.Name = "groupBox1";
            this.groupBox1.Size = new System.Drawing.Size(394, 173);
            this.groupBox1.TabIndex = 4;
            this.groupBox1.TabStop = false;
            this.groupBox1.Text = "General Info";
            // 
            // edVersion
            // 
            this.edVersion.BorderStyle = System.Windows.Forms.BorderStyle.None;
            this.edVersion.Location = new System.Drawing.Point(91, 144);
            this.edVersion.Name = "edVersion";
            this.edVersion.ReadOnly = true;
            this.edVersion.Size = new System.Drawing.Size(282, 15);
            this.edVersion.TabIndex = 1;
            this.edVersion.TabStop = false;
            // 
            // edVersionInfo
            // 
            this.edVersionInfo.BorderStyle = System.Windows.Forms.BorderStyle.None;
            this.edVersionInfo.Location = new System.Drawing.Point(91, 113);
            this.edVersionInfo.Name = "edVersionInfo";
            this.edVersionInfo.ReadOnly = true;
            this.edVersionInfo.Size = new System.Drawing.Size(282, 15);
            this.edVersionInfo.TabIndex = 1;
            this.edVersionInfo.TabStop = false;
            // 
            // edManufacturer
            // 
            this.edManufacturer.BorderStyle = System.Windows.Forms.BorderStyle.None;
            this.edManufacturer.Location = new System.Drawing.Point(91, 82);
            this.edManufacturer.Name = "edManufacturer";
            this.edManufacturer.ReadOnly = true;
            this.edManufacturer.Size = new System.Drawing.Size(282, 15);
            this.edManufacturer.TabIndex = 1;
            this.edManufacturer.TabStop = false;
            // 
            // edFamilyName
            // 
            this.edFamilyName.BorderStyle = System.Windows.Forms.BorderStyle.None;
            this.edFamilyName.Location = new System.Drawing.Point(91, 51);
            this.edFamilyName.Name = "edFamilyName";
            this.edFamilyName.ReadOnly = true;
            this.edFamilyName.Size = new System.Drawing.Size(282, 15);
            this.edFamilyName.TabIndex = 1;
            this.edFamilyName.TabStop = false;
            // 
            // edProductName
            // 
            this.edProductName.BorderStyle = System.Windows.Forms.BorderStyle.None;
            this.edProductName.Location = new System.Drawing.Point(91, 19);
            this.edProductName.Name = "edProductName";
            this.edProductName.ReadOnly = true;
            this.edProductName.Size = new System.Drawing.Size(282, 15);
            this.edProductName.TabIndex = 1;
            this.edProductName.TabStop = false;
            // 
            // label5
            // 
            this.label5.AutoSize = true;
            this.label5.Location = new System.Drawing.Point(40, 144);
            this.label5.Name = "label5";
            this.label5.Size = new System.Drawing.Size(48, 13);
            this.label5.TabIndex = 0;
            this.label5.Text = "Version:";
            // 
            // label4
            // 
            this.label4.AutoSize = true;
            this.label4.Location = new System.Drawing.Point(19, 113);
            this.label4.Name = "label4";
            this.label4.Size = new System.Drawing.Size(72, 13);
            this.label4.TabIndex = 0;
            this.label4.Text = "Version Info:";
            // 
            // label3
            // 
            this.label3.AutoSize = true;
            this.label3.Location = new System.Drawing.Point(12, 82);
            this.label3.Name = "label3";
            this.label3.Size = new System.Drawing.Size(80, 13);
            this.label3.TabIndex = 0;
            this.label3.Text = "Manufacturer:";
            // 
            // label2
            // 
            this.label2.AutoSize = true;
            this.label2.Location = new System.Drawing.Point(15, 51);
            this.label2.Name = "label2";
            this.label2.Size = new System.Drawing.Size(74, 13);
            this.label2.TabIndex = 0;
            this.label2.Text = "Family Name:";
            // 
            // label1
            // 
            this.label1.AutoSize = true;
            this.label1.Location = new System.Drawing.Point(7, 20);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(82, 13);
            this.label1.TabIndex = 0;
            this.label1.Text = "Product Name:";
            // 
            // groupBox2
            // 
            this.groupBox2.Controls.Add(this.btnListBadCaps);
            this.groupBox2.Controls.Add(this.chkResetCapsOnExit);
            this.groupBox2.Controls.Add(this.btnResetAllCaps);
            this.groupBox2.Controls.Add(this.btnTestCap);
            this.groupBox2.Controls.Add(this.label8);
            this.groupBox2.Controls.Add(this.label7);
            this.groupBox2.Controls.Add(this.label6);
            this.groupBox2.Controls.Add(this.listCaps);
            this.groupBox2.Controls.Add(this.edExtendedCaps);
            this.groupBox2.Controls.Add(this.edCustomCaps);
            this.groupBox2.Controls.Add(this.edTotalCaps);
            this.groupBox2.Location = new System.Drawing.Point(10, 194);
            this.groupBox2.Name = "groupBox2";
            this.groupBox2.Size = new System.Drawing.Size(394, 256);
            this.groupBox2.TabIndex = 6;
            this.groupBox2.TabStop = false;
            this.groupBox2.Text = "Capability Info";
            // 
            // btnListBadCaps
            // 
            this.btnListBadCaps.Location = new System.Drawing.Point(246, 182);
            this.btnListBadCaps.Name = "btnListBadCaps";
            this.btnListBadCaps.Size = new System.Drawing.Size(127, 23);
            this.btnListBadCaps.TabIndex = 5;
            this.btnListBadCaps.Text = "List Bad Capabilities...";
            this.btnListBadCaps.UseVisualStyleBackColor = true;
            this.btnListBadCaps.Click += new System.EventHandler(this.btnListBadCaps_Click);
            // 
            // chkResetCapsOnExit
            // 
            this.chkResetCapsOnExit.AutoSize = true;
            this.chkResetCapsOnExit.Checked = true;
            this.chkResetCapsOnExit.CheckState = System.Windows.Forms.CheckState.Checked;
            this.chkResetCapsOnExit.Location = new System.Drawing.Point(11, 233);
            this.chkResetCapsOnExit.Name = "chkResetCapsOnExit";
            this.chkResetCapsOnExit.Size = new System.Drawing.Size(122, 17);
            this.chkResetCapsOnExit.TabIndex = 4;
            this.chkResetCapsOnExit.Text = "Reset Caps On Exit";
            this.chkResetCapsOnExit.UseVisualStyleBackColor = true;
            this.chkResetCapsOnExit.CheckedChanged += new System.EventHandler(this.chkResetCapsOnExit_CheckedChanged);
            // 
            // btnResetAllCaps
            // 
            this.btnResetAllCaps.Location = new System.Drawing.Point(246, 152);
            this.btnResetAllCaps.Name = "btnResetAllCaps";
            this.btnResetAllCaps.Size = new System.Drawing.Size(127, 23);
            this.btnResetAllCaps.TabIndex = 3;
            this.btnResetAllCaps.Text = "Reset All Capabilities";
            this.btnResetAllCaps.UseVisualStyleBackColor = true;
            this.btnResetAllCaps.Click += new System.EventHandler(this.btnResetAllCaps_Click);
            // 
            // btnTestCap
            // 
            this.btnTestCap.Location = new System.Drawing.Point(246, 122);
            this.btnTestCap.Name = "btnTestCap";
            this.btnTestCap.Size = new System.Drawing.Size(128, 23);
            this.btnTestCap.TabIndex = 2;
            this.btnTestCap.Text = "Test Capability ...";
            this.btnTestCap.UseVisualStyleBackColor = true;
            this.btnTestCap.Click += new System.EventHandler(this.btnTestCap_Click);
            // 
            // label8
            // 
            this.label8.AutoSize = true;
            this.label8.Location = new System.Drawing.Point(243, 87);
            this.label8.Name = "label8";
            this.label8.Size = new System.Drawing.Size(86, 13);
            this.label8.TabIndex = 1;
            this.label8.Text = "Extended Caps:";
            // 
            // label7
            // 
            this.label7.AutoSize = true;
            this.label7.Location = new System.Drawing.Point(253, 59);
            this.label7.Name = "label7";
            this.label7.Size = new System.Drawing.Size(77, 13);
            this.label7.TabIndex = 1;
            this.label7.Text = "Custom Caps:";
            // 
            // label6
            // 
            this.label6.AutoSize = true;
            this.label6.Location = new System.Drawing.Point(264, 32);
            this.label6.Name = "label6";
            this.label6.Size = new System.Drawing.Size(62, 13);
            this.label6.TabIndex = 1;
            this.label6.Text = "Total Caps:";
            // 
            // listCaps
            // 
            this.listCaps.FormattingEnabled = true;
            this.listCaps.HorizontalScrollbar = true;
            this.listCaps.Location = new System.Drawing.Point(10, 20);
            this.listCaps.Name = "listCaps";
            this.listCaps.Size = new System.Drawing.Size(217, 186);
            this.listCaps.Sorted = true;
            this.listCaps.TabIndex = 0;
            // 
            // edExtendedCaps
            // 
            this.edExtendedCaps.BorderStyle = System.Windows.Forms.BorderStyle.None;
            this.edExtendedCaps.Location = new System.Drawing.Point(331, 87);
            this.edExtendedCaps.Name = "edExtendedCaps";
            this.edExtendedCaps.ReadOnly = true;
            this.edExtendedCaps.Size = new System.Drawing.Size(42, 15);
            this.edExtendedCaps.TabIndex = 1;
            this.edExtendedCaps.TabStop = false;
            // 
            // edCustomCaps
            // 
            this.edCustomCaps.BorderStyle = System.Windows.Forms.BorderStyle.None;
            this.edCustomCaps.Location = new System.Drawing.Point(331, 59);
            this.edCustomCaps.Name = "edCustomCaps";
            this.edCustomCaps.ReadOnly = true;
            this.edCustomCaps.Size = new System.Drawing.Size(42, 15);
            this.edCustomCaps.TabIndex = 1;
            this.edCustomCaps.TabStop = false;
            // 
            // edTotalCaps
            // 
            this.edTotalCaps.BorderStyle = System.Windows.Forms.BorderStyle.None;
            this.edTotalCaps.Location = new System.Drawing.Point(331, 32);
            this.edTotalCaps.Name = "edTotalCaps";
            this.edTotalCaps.ReadOnly = true;
            this.edTotalCaps.Size = new System.Drawing.Size(42, 15);
            this.edTotalCaps.TabIndex = 1;
            this.edTotalCaps.TabStop = false;
            // 
            // GroupBox3
            // 
            this.GroupBox3.Controls.Add(this.btnRefreshCustomData);
            this.GroupBox3.Controls.Add(this.btnShowUIOnly);
            this.GroupBox3.Controls.Add(this.txtDSData);
            this.GroupBox3.Controls.Add(this.TextBox1);
            this.GroupBox3.Controls.Add(this.TextBox2);
            this.GroupBox3.Controls.Add(this.TextBox3);
            this.GroupBox3.Location = new System.Drawing.Point(417, 9);
            this.GroupBox3.Name = "GroupBox3";
            this.GroupBox3.Size = new System.Drawing.Size(317, 441);
            this.GroupBox3.TabIndex = 7;
            this.GroupBox3.TabStop = false;
            this.GroupBox3.Text = "Custom Data";
            // 
            // btnRefreshCustomData
            // 
            this.btnRefreshCustomData.Location = new System.Drawing.Point(170, 405);
            this.btnRefreshCustomData.Name = "btnRefreshCustomData";
            this.btnRefreshCustomData.Size = new System.Drawing.Size(88, 23);
            this.btnRefreshCustomData.TabIndex = 4;
            this.btnRefreshCustomData.Text = "Refresh Data";
            this.btnRefreshCustomData.UseVisualStyleBackColor = true;
            this.btnRefreshCustomData.Click += new System.EventHandler(this.btnRefreshCustomData_Click);
            // 
            // btnShowUIOnly
            // 
            this.btnShowUIOnly.Location = new System.Drawing.Point(46, 407);
            this.btnShowUIOnly.Name = "btnShowUIOnly";
            this.btnShowUIOnly.Size = new System.Drawing.Size(93, 23);
            this.btnShowUIOnly.TabIndex = 3;
            this.btnShowUIOnly.Text = "Show UI Only...";
            this.btnShowUIOnly.UseVisualStyleBackColor = true;
            this.btnShowUIOnly.Click += new System.EventHandler(this.btnShowUIOnly_Click);
            // 
            // txtDSData
            // 
            this.txtDSData.Location = new System.Drawing.Point(7, 19);
            this.txtDSData.Multiline = true;
            this.txtDSData.Name = "txtDSData";
            this.txtDSData.ReadOnly = true;
            this.txtDSData.ScrollBars = System.Windows.Forms.ScrollBars.Both;
            this.txtDSData.Size = new System.Drawing.Size(304, 379);
            this.txtDSData.TabIndex = 2;
            // 
            // TextBox1
            // 
            this.TextBox1.BorderStyle = System.Windows.Forms.BorderStyle.None;
            this.TextBox1.Location = new System.Drawing.Point(331, 113);
            this.TextBox1.Name = "TextBox1";
            this.TextBox1.ReadOnly = true;
            this.TextBox1.Size = new System.Drawing.Size(42, 15);
            this.TextBox1.TabIndex = 1;
            this.TextBox1.TabStop = false;
            // 
            // TextBox2
            // 
            this.TextBox2.BorderStyle = System.Windows.Forms.BorderStyle.None;
            this.TextBox2.Location = new System.Drawing.Point(331, 72);
            this.TextBox2.Name = "TextBox2";
            this.TextBox2.ReadOnly = true;
            this.TextBox2.Size = new System.Drawing.Size(42, 15);
            this.TextBox2.TabIndex = 1;
            this.TextBox2.TabStop = false;
            // 
            // TextBox3
            // 
            this.TextBox3.BorderStyle = System.Windows.Forms.BorderStyle.None;
            this.TextBox3.Location = new System.Drawing.Point(331, 32);
            this.TextBox3.Name = "TextBox3";
            this.TextBox3.ReadOnly = true;
            this.TextBox3.Size = new System.Drawing.Size(42, 15);
            this.TextBox3.TabIndex = 1;
            this.TextBox3.TabStop = false;
            // 
            // groupBox4
            // 
            this.groupBox4.Controls.Add(this.txtJSON);
            this.groupBox4.Controls.Add(this.textBox5);
            this.groupBox4.Controls.Add(this.textBox6);
            this.groupBox4.Controls.Add(this.textBox7);
            this.groupBox4.Location = new System.Drawing.Point(743, 9);
            this.groupBox4.Name = "groupBox4";
            this.groupBox4.Size = new System.Drawing.Size(317, 441);
            this.groupBox4.TabIndex = 7;
            this.groupBox4.TabStop = false;
            this.groupBox4.Text = "JSON Details";
            // 
            // txtJSON
            // 
            this.txtJSON.Location = new System.Drawing.Point(7, 19);
            this.txtJSON.Multiline = true;
            this.txtJSON.Name = "txtJSON";
            this.txtJSON.ReadOnly = true;
            this.txtJSON.ScrollBars = System.Windows.Forms.ScrollBars.Both;
            this.txtJSON.Size = new System.Drawing.Size(304, 409);
            this.txtJSON.TabIndex = 2;
            // 
            // textBox5
            // 
            this.textBox5.BorderStyle = System.Windows.Forms.BorderStyle.None;
            this.textBox5.Location = new System.Drawing.Point(331, 113);
            this.textBox5.Name = "textBox5";
            this.textBox5.ReadOnly = true;
            this.textBox5.Size = new System.Drawing.Size(42, 15);
            this.textBox5.TabIndex = 1;
            this.textBox5.TabStop = false;
            // 
            // textBox6
            // 
            this.textBox6.BorderStyle = System.Windows.Forms.BorderStyle.None;
            this.textBox6.Location = new System.Drawing.Point(331, 72);
            this.textBox6.Name = "textBox6";
            this.textBox6.ReadOnly = true;
            this.textBox6.Size = new System.Drawing.Size(42, 15);
            this.textBox6.TabIndex = 1;
            this.textBox6.TabStop = false;
            // 
            // textBox7
            // 
            this.textBox7.BorderStyle = System.Windows.Forms.BorderStyle.None;
            this.textBox7.Location = new System.Drawing.Point(331, 32);
            this.textBox7.Name = "textBox7";
            this.textBox7.ReadOnly = true;
            this.textBox7.Size = new System.Drawing.Size(42, 15);
            this.textBox7.TabIndex = 1;
            this.textBox7.TabStop = false;
            // 
            // OKbutton
            // 
            this.OKbutton.DialogResult = System.Windows.Forms.DialogResult.Cancel;
            this.OKbutton.Location = new System.Drawing.Point(490, 456);
            this.OKbutton.Name = "OKbutton";
            this.OKbutton.Size = new System.Drawing.Size(93, 23);
            this.OKbutton.TabIndex = 8;
            this.OKbutton.Text = "OK";
            this.OKbutton.UseVisualStyleBackColor = true;
            this.OKbutton.Click += new System.EventHandler(this.OKbutton_Click);
            // 
            // SourcePropsDlg
            // 
            this.AcceptButton = this.OKbutton;
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(1072, 488);
            this.Controls.Add(this.OKbutton);
            this.Controls.Add(this.groupBox4);
            this.Controls.Add(this.GroupBox3);
            this.Controls.Add(this.groupBox2);
            this.Controls.Add(this.groupBox1);
            this.Font = new System.Drawing.Font("Segoe UI", 8.25F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedDialog;
            this.Name = "SourcePropsDlg";
            this.Text = "Source Properties";
            this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.SourcePropsDlg_FormClosing);
            this.FormClosed += new System.Windows.Forms.FormClosedEventHandler(this.SourcePropsDlg_FormClosed);
            this.Load += new System.EventHandler(this.SourcePropsDlg_Load);
            this.groupBox1.ResumeLayout(false);
            this.groupBox1.PerformLayout();
            this.groupBox2.ResumeLayout(false);
            this.groupBox2.PerformLayout();
            this.GroupBox3.ResumeLayout(false);
            this.GroupBox3.PerformLayout();
            this.groupBox4.ResumeLayout(false);
            this.groupBox4.PerformLayout();
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.GroupBox groupBox1;
        private System.Windows.Forms.TextBox edVersion;
        private System.Windows.Forms.TextBox edVersionInfo;
        private System.Windows.Forms.TextBox edManufacturer;
        private System.Windows.Forms.TextBox edFamilyName;
        private System.Windows.Forms.TextBox edProductName;
        private System.Windows.Forms.Label label5;
        private System.Windows.Forms.Label label4;
        private System.Windows.Forms.Label label3;
        private System.Windows.Forms.Label label2;
        private System.Windows.Forms.Label label1;
        private System.Windows.Forms.GroupBox groupBox2;
        private System.Windows.Forms.Label label8;
        private System.Windows.Forms.Label label7;
        private System.Windows.Forms.Label label6;
        private System.Windows.Forms.ListBox listCaps;
        private System.Windows.Forms.TextBox edExtendedCaps;
        private System.Windows.Forms.TextBox edCustomCaps;
        private System.Windows.Forms.TextBox edTotalCaps;
        private System.Windows.Forms.GroupBox GroupBox3;
        internal System.Windows.Forms.TextBox txtDSData;
        private System.Windows.Forms.TextBox TextBox1;
        private System.Windows.Forms.TextBox TextBox2;
        private System.Windows.Forms.TextBox TextBox3;
        private System.Windows.Forms.GroupBox groupBox4;
        internal System.Windows.Forms.TextBox txtJSON;
        private System.Windows.Forms.TextBox textBox5;
        private System.Windows.Forms.TextBox textBox6;
        private System.Windows.Forms.TextBox textBox7;
        private System.Windows.Forms.Button btnTestCap;
        private System.Windows.Forms.Button btnResetAllCaps;
        private System.Windows.Forms.Button btnShowUIOnly;
        private System.Windows.Forms.Button btnRefreshCustomData;
        private System.Windows.Forms.Button OKbutton;
        private System.Windows.Forms.CheckBox chkResetCapsOnExit;
        private System.Windows.Forms.Button btnListBadCaps;
    }
}